//! The sampling engine: turns raw /proc and /sys readings into [`Snapshot`]s,
//! accumulates history buckets and lifetime totals for the persistence layer.
//!
//! The engine performs no D-Bus or database I/O itself, which keeps it easy to
//! test against a fake `/proc` + `/sys` tree.

mod history;
pub mod service;

pub use history::{downsample_net, downsample_resources, NetPoint, ResPoint};

use crate::config::{Settings, AUTO_INTERFACE};
use crate::db::{NetBucket, ResBucket};
use crate::network::iface::{self, InterfaceInfo};
use crate::network::RateCalc;
use crate::resources::cpu::{self, CpuCalc};
use crate::resources::disk::{self, DiskIoCalc, DiskUsage};
use crate::resources::memory::{self, MemInfo};
use crate::resources::system::{self, SystemInfo};
use serde::Serialize;
use std::collections::{HashMap, HashSet};
use std::fs;
use std::path::PathBuf;
use std::time::{Duration, Instant};

/// How often interface lists / default route are re-read.
const RESCAN_EVERY: Duration = Duration::from_secs(10);
/// Upper bound for buffered, unflushed buckets if the database keeps failing.
const MAX_PENDING: usize = 20_000;

#[derive(Debug, Clone)]
pub struct Paths {
    pub proc: PathBuf,
    pub sys: PathBuf,
    pub os_release: PathBuf,
}

impl Default for Paths {
    fn default() -> Self {
        Self { proc: "/proc".into(), sys: "/sys".into(), os_release: "/etc/os-release".into() }
    }
}

#[derive(Debug, Clone, Serialize)]
pub struct NetworkStatus {
    pub available: bool,
    pub error: Option<String>,
    pub iface: Option<String>,
    /// True when the interface was picked automatically.
    pub auto: bool,
    pub info: Option<InterfaceInfo>,
    pub ip: Option<String>,
    pub rx_bps: f64,
    pub tx_bps: f64,
    pub session_rx: u64,
    pub session_tx: u64,
    /// Lifetime totals (persisted) for the current interface.
    pub total_rx: u64,
    pub total_tx: u64,
}

#[derive(Debug, Clone, Serialize)]
pub struct ResourceStatus {
    pub cpu_pct: Option<f64>,
    pub cores: usize,
    pub load: Option<[f64; 3]>,
    pub memory: Option<MemInfo>,
    pub disk: Option<DiskUsage>,
    pub disk_read_bps: Option<f64>,
    pub disk_write_bps: Option<f64>,
    pub uptime_secs: Option<f64>,
}

#[derive(Debug, Clone, Serialize)]
pub struct Snapshot {
    pub ts: i64,
    pub interval_ms: u64,
    pub network: NetworkStatus,
    pub resources: ResourceStatus,
    pub system: SystemInfo,
}

/// Buffered data waiting for the next database transaction.
#[derive(Debug, Default)]
pub struct Flush {
    pub net: Vec<NetBucket>,
    pub res: Vec<ResBucket>,
    pub totals: Vec<(String, u64, u64)>,
}

impl Flush {
    pub fn is_empty(&self) -> bool {
        self.net.is_empty() && self.res.is_empty() && self.totals.is_empty()
    }
}

struct NetAcc {
    start: i64,
    iface: String,
    rx: u64,
    tx: u64,
    seen: bool,
}

#[derive(Default)]
struct ResAcc {
    start: i64,
    n: u32,
    cpu: f64,
    mem: f64,
    swap: f64,
    dr: f64,
    dw: f64,
}

pub struct Engine {
    paths: Paths,
    settings: Settings,
    rate: RateCalc,
    cpu: CpuCalc,
    dio: DiskIoCalc,
    ifaces: Vec<InterfaceInfo>,
    ips: HashMap<String, String>,
    default_route: Option<String>,
    last_scan: Option<Instant>,
    devices: HashSet<String>,
    session: (u64, u64),
    totals: HashMap<String, (u64, u64)>,
    dirty_totals: HashSet<String>,
    net_acc: Option<NetAcc>,
    res_acc: ResAcc,
    pending_net: Vec<NetBucket>,
    pending_res: Vec<ResBucket>,
    sysinfo: SystemInfo,
    last_net_error: Option<String>,
}

fn read(p: PathBuf) -> Option<String> {
    fs::read_to_string(p).ok()
}

impl Engine {
    pub fn new(paths: Paths, settings: Settings, totals: HashMap<String, (u64, u64)>) -> Self {
        let stat = read(paths.proc.join("stat")).unwrap_or_default();
        let sysinfo = SystemInfo {
            hostname: read(paths.proc.join("sys/kernel/hostname")).map(|s| s.trim().to_string()).unwrap_or_default(),
            os: read(paths.os_release.clone()).and_then(|s| system::parse_os_pretty_name(&s)).unwrap_or_else(|| "Linux".into()),
            kernel: read(paths.proc.join("sys/kernel/osrelease")).map(|s| s.trim().to_string()).unwrap_or_default(),
            cpu_model: read(paths.proc.join("cpuinfo")).and_then(|s| cpu::parse_model(&s)).unwrap_or_default(),
            cores: cpu::count_cores(&stat),
        };
        Self {
            paths,
            settings,
            rate: RateCalc::new(),
            cpu: CpuCalc::default(),
            dio: DiskIoCalc::default(),
            ifaces: vec![],
            ips: HashMap::new(),
            default_route: None,
            last_scan: None,
            devices: HashSet::new(),
            session: (0, 0),
            totals,
            dirty_totals: HashSet::new(),
            net_acc: None,
            res_acc: ResAcc::default(),
            pending_net: vec![],
            pending_res: vec![],
            sysinfo,
            last_net_error: None,
        }
    }

    pub fn settings(&self) -> &Settings {
        &self.settings
    }

    pub fn apply_settings(&mut self, s: Settings) {
        if s.interface != self.settings.interface {
            self.last_scan = None; // re-resolve immediately
        }
        self.settings = s;
    }

    pub fn interfaces(&self) -> &[InterfaceInfo] {
        &self.ifaces
    }

    /// Force-refresh the interface list (used by the D-Bus `GetInterfaces`).
    pub fn rescan(&mut self) {
        self.scan();
    }

    fn scan(&mut self) {
        self.ifaces = iface::list_interfaces(&self.paths.sys.join("class/net"));
        self.ips = iface::ipv4_addresses();
        self.default_route = read(self.paths.proc.join("net/route")).and_then(|s| iface::parse_default_route(&s));
        self.devices = disk::physical_devices(&self.paths.sys.join("block"));
        self.last_scan = Some(Instant::now());
    }

    fn resolve_iface(&self) -> Option<String> {
        if self.settings.interface == AUTO_INTERFACE {
            iface::choose_auto(&self.ifaces, self.default_route.as_deref())
        } else {
            Some(self.settings.interface.clone())
        }
    }

    /// Take one sample. `now` drives rate maths, `wall` stamps history buckets.
    pub fn tick(&mut self, now: Instant, wall: i64) -> Snapshot {
        if self.last_scan.is_none_or(|t| now.saturating_duration_since(t) >= RESCAN_EVERY) {
            self.scan();
        }
        let network = self.sample_network(now, wall);
        let resources = self.sample_resources(now);
        self.accumulate_resources(&resources, wall);
        self.finalize(wall, false);
        Snapshot { ts: wall, interval_ms: self.settings.refresh_ms, network, resources, system: self.sysinfo.clone() }
    }

    fn sample_network(&mut self, now: Instant, wall: i64) -> NetworkStatus {
        let auto = self.settings.interface == AUTO_INTERFACE;
        let mut st = NetworkStatus {
            available: false,
            error: None,
            iface: None,
            auto,
            info: None,
            ip: None,
            rx_bps: 0.0,
            tx_bps: 0.0,
            session_rx: self.session.0,
            session_tx: self.session.1,
            total_rx: 0,
            total_tx: 0,
        };
        let Some(name) = self.resolve_iface() else {
            self.rate.reset();
            st.error = Some("no active network interface".into());
            return st;
        };
        st.iface = Some(name.clone());
        st.info = self.ifaces.iter().find(|i| i.name == name).cloned();
        st.ip = self.ips.get(&name).cloned();
        let sys_net = self.paths.sys.join("class/net");

        match iface::read_counters(&sys_net, &name) {
            Ok((rx, tx)) => {
                st.available = true;
                self.last_net_error = None;
                if let Some(d) = self.rate.update(&name, rx, tx, now) {
                    st.rx_bps = d.rx_bps();
                    st.tx_bps = d.tx_bps();
                    self.session.0 += d.rx_bytes;
                    self.session.1 += d.tx_bytes;
                    let t = self.totals.entry(name.clone()).or_default();
                    t.0 += d.rx_bytes;
                    t.1 += d.tx_bytes;
                    self.dirty_totals.insert(name.clone());
                    // a delta covers the interval that ended now, so the bucket starts d.secs earlier
                    let began = (wall as f64 - d.secs).round() as i64;
                    let acc = self.net_acc.get_or_insert(NetAcc { start: began, iface: name.clone(), rx: 0, tx: 0, seen: false });
                    if acc.iface != name && acc.seen {
                        // interface changed mid-bucket: close the old one first
                        let secs = (wall - acc.start).max(1) as u32;
                        self.pending_net.push(NetBucket { ts: acc.start, secs, iface: acc.iface.clone(), rx_bytes: acc.rx, tx_bytes: acc.tx });
                        *acc = NetAcc { start: began, iface: name.clone(), rx: 0, tx: 0, seen: false };
                    }
                    acc.iface = name.clone();
                    acc.rx += d.rx_bytes;
                    acc.tx += d.tx_bytes;
                    acc.seen = true;
                }
            }
            Err(e) => {
                self.rate.reset();
                self.last_scan = None; // interface may have vanished: rescan next tick
                let msg = if e.kind() == std::io::ErrorKind::PermissionDenied {
                    format!("permission denied reading counters of {name}")
                } else {
                    format!("interface {name} is unavailable")
                };
                if self.last_net_error.as_deref() != Some(&msg) {
                    tracing::warn!("{msg}: {e}");
                    self.last_net_error = Some(msg.clone());
                }
                st.error = Some(msg);
            }
        }
        let (trx, ttx) = self.totals.get(&name).copied().unwrap_or_default();
        st.total_rx = trx;
        st.total_tx = ttx;
        st.session_rx = self.session.0;
        st.session_tx = self.session.1;
        st
    }

    fn sample_resources(&mut self, now: Instant) -> ResourceStatus {
        let stat = read(self.paths.proc.join("stat"));
        let cpu_pct = stat.as_deref().and_then(cpu::parse_cpu_times).and_then(|t| self.cpu.update(t));
        let (disk_read_bps, disk_write_bps) = match read(self.paths.proc.join("diskstats")) {
            Some(s) => {
                let (r, w) = disk::parse_diskstats(&s, &self.devices);
                match self.dio.update(r, w, now) {
                    Some((r, w)) => (Some(r), Some(w)),
                    None => (None, None),
                }
            }
            None => (None, None),
        };
        ResourceStatus {
            cpu_pct,
            cores: self.sysinfo.cores,
            load: read(self.paths.proc.join("loadavg")).and_then(|s| cpu::parse_loadavg(&s)),
            memory: read(self.paths.proc.join("meminfo")).and_then(|s| memory::parse_meminfo(&s)),
            disk: disk::disk_usage(&self.settings.disk_mount),
            disk_read_bps,
            disk_write_bps,
            uptime_secs: read(self.paths.proc.join("uptime")).and_then(|s| system::parse_uptime(&s)),
        }
    }

    fn accumulate_resources(&mut self, r: &ResourceStatus, wall: i64) {
        if !self.settings.record_resources {
            return;
        }
        let (Some(cpu), Some(m)) = (r.cpu_pct, r.memory.as_ref()) else { return };
        let a = &mut self.res_acc;
        if a.n == 0 {
            a.start = wall;
        }
        a.n += 1;
        a.cpu += cpu;
        a.mem += m.mem_pct;
        a.swap += m.swap_pct;
        a.dr += r.disk_read_bps.unwrap_or(0.0);
        a.dw += r.disk_write_bps.unwrap_or(0.0);
    }

    /// Close buckets that reached the persist interval (or all of them when `force`).
    pub fn finalize(&mut self, wall: i64, force: bool) {
        let width = self.settings.persist_interval_secs as i64;
        if let Some(acc) = &self.net_acc
            && (force || wall - acc.start >= width) {
                let acc = self.net_acc.take().unwrap();
                if acc.seen {
                    let secs = (wall - acc.start).max(1) as u32;
                    self.pending_net.push(NetBucket { ts: acc.start, secs, iface: acc.iface, rx_bytes: acc.rx, tx_bytes: acc.tx });
                }
            }
        let a = &self.res_acc;
        if a.n > 0 && (force || wall - a.start >= width) {
            let n = a.n as f64;
            self.pending_res.push(ResBucket {
                ts: a.start,
                secs: (wall - a.start).max(1) as u32,
                cpu_pct: a.cpu / n,
                mem_pct: a.mem / n,
                swap_pct: a.swap / n,
                disk_read: a.dr / n,
                disk_write: a.dw / n,
            });
            self.res_acc = ResAcc::default();
        }
        if self.pending_net.len() > MAX_PENDING {
            self.pending_net.drain(..self.pending_net.len() - MAX_PENDING);
        }
        if self.pending_res.len() > MAX_PENDING {
            self.pending_res.drain(..self.pending_res.len() - MAX_PENDING);
        }
    }

    /// Drain everything that should be written to the database.
    pub fn take_flush(&mut self) -> Flush {
        let totals = self
            .dirty_totals
            .drain()
            .filter_map(|k| self.totals.get(&k).map(|t| (k, t.0, t.1)))
            .collect();
        Flush { net: std::mem::take(&mut self.pending_net), res: std::mem::take(&mut self.pending_res), totals }
    }

    /// Put a failed flush back so it is retried (older data first).
    pub fn restore_flush(&mut self, f: Flush) {
        let mut net = f.net;
        net.append(&mut self.pending_net);
        self.pending_net = net;
        let mut res = f.res;
        res.append(&mut self.pending_res);
        self.pending_res = res;
        for (k, _, _) in f.totals {
            self.dirty_totals.insert(k);
        }
    }

    /// Buckets not yet written, plus the bucket currently being filled.
    pub fn pending_net_since(&self, since: i64, wall: i64) -> Vec<NetBucket> {
        let mut v: Vec<NetBucket> = self.pending_net.iter().filter(|b| b.ts >= since).cloned().collect();
        if let Some(a) = self.net_acc.as_ref().filter(|a| a.seen && a.start >= since) {
            v.push(NetBucket { ts: a.start, secs: (wall - a.start).max(1) as u32, iface: a.iface.clone(), rx_bytes: a.rx, tx_bytes: a.tx });
        }
        v
    }

    pub fn pending_res_since(&self, since: i64) -> Vec<ResBucket> {
        self.pending_res.iter().filter(|b| b.ts >= since).cloned().collect()
    }
}

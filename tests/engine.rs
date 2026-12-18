//! Engine driven against a fake /proc + /sys tree.

use resmon::config::Settings;
use resmon::db::Store;
use resmon::monitoring::{Engine, Paths};
use std::fs;
use std::path::Path;
use std::time::{Duration, Instant};

fn write(root: &Path, rel: &str, content: &str) {
    let p = root.join(rel);
    fs::create_dir_all(p.parent().unwrap()).unwrap();
    fs::write(p, content).unwrap();
}

fn set_counters(root: &Path, iface: &str, rx: u64, tx: u64) {
    write(root, &format!("sys/class/net/{iface}/statistics/rx_bytes"), &format!("{rx}\n"));
    write(root, &format!("sys/class/net/{iface}/statistics/tx_bytes"), &format!("{tx}\n"));
}

fn add_iface(root: &Path, iface: &str, kind_wifi: bool, state: &str) {
    write(root, &format!("sys/class/net/{iface}/type"), "1\n");
    write(root, &format!("sys/class/net/{iface}/operstate"), &format!("{state}\n"));
    if kind_wifi {
        fs::create_dir_all(root.join(format!("sys/class/net/{iface}/wireless"))).unwrap();
    }
    set_counters(root, iface, 0, 0);
}

fn fake_system(root: &Path) {
    add_iface(root, "eth0", false, "up");
    write(root, "proc/net/route", "Iface\tDestination\tGateway\tFlags\tRefCnt\tUse\tMetric\tMask\tMTU\tWindow\tIRTT\neth0\t00000000\t0100A8C0\t0003\t0\t0\t100\t00000000\t0\t0\t0\n");
    write(root, "proc/stat", "cpu  100 0 100 700 100 0 0 0 0 0\ncpu0 100 0 100 700 100 0 0 0 0 0\n");
    write(root, "proc/meminfo", "MemTotal: 1000 kB\nMemAvailable: 250 kB\nSwapTotal: 100 kB\nSwapFree: 100 kB\n");
    write(root, "proc/uptime", "3600.5 100.0\n");
    write(root, "proc/loadavg", "0.5 0.4 0.3 1/100 1\n");
    write(root, "proc/diskstats", "   8  0 sda 1 0 0 0 1 0 0 0 0 0 0\n");
    write(root, "proc/cpuinfo", "model name\t: Fake CPU\n");
    write(root, "proc/sys/kernel/hostname", "fakehost\n");
    write(root, "proc/sys/kernel/osrelease", "9.9.9\n");
    write(root, "etc/os-release", "PRETTY_NAME=\"Fake OS\"\n");
    fs::create_dir_all(root.join("sys/block/sda")).unwrap();
}

fn engine(root: &Path, settings: Settings) -> Engine {
    let paths = Paths { proc: root.join("proc"), sys: root.join("sys"), os_release: root.join("etc/os-release") };
    Engine::new(paths, settings, Default::default())
}

#[test]
fn full_sampling_cycle_with_resets_and_vanishing_interface() {
    let t = tempfile::tempdir().unwrap();
    let r = t.path();
    fake_system(r);
    let mut e = engine(r, Settings::default());
    let b = Instant::now();
    let at = |s: u64| b + Duration::from_secs(s);

    // 1st tick: baseline only
    set_counters(r, "eth0", 1_000, 1_000);
    let s = e.tick(at(0), 1000);
    assert!(s.network.available);
    assert_eq!(s.network.iface.as_deref(), Some("eth0"));
    assert!(s.network.auto);
    assert_eq!(s.network.rx_bps, 0.0);
    assert_eq!(s.system.hostname, "fakehost");
    assert_eq!(s.system.os, "Fake OS");
    assert_eq!(s.resources.uptime_secs, Some(3600.5));
    assert_eq!(s.resources.memory.unwrap().mem_pct, 75.0);
    assert_eq!(s.resources.cpu_pct, None, "needs two samples");

    // 2nd tick: +2000 rx / +500 tx over 2 s; CPU +50% busy
    set_counters(r, "eth0", 3_000, 1_500);
    write(r, "proc/stat", "cpu  150 0 150 800 100 0 0 0 0 0\n");
    let s = e.tick(at(2), 1002);
    assert_eq!(s.network.rx_bps, 1000.0);
    assert_eq!(s.network.tx_bps, 250.0);
    assert_eq!((s.network.session_rx, s.network.session_tx), (2000, 500));
    assert_eq!((s.network.total_rx, s.network.total_tx), (2000, 500));
    assert_eq!(s.resources.cpu_pct, Some(50.0));

    // counter reset (e.g. driver reload): no negative / huge rate, recovers next tick
    set_counters(r, "eth0", 10, 10);
    let s = e.tick(at(3), 1003);
    assert_eq!((s.network.rx_bps, s.network.tx_bps), (0.0, 0.0));
    assert_eq!(s.network.session_rx, 2000);
    set_counters(r, "eth0", 1010, 10);
    assert_eq!(e.tick(at(4), 1004).network.rx_bps, 1000.0);

    // interface vanishes
    fs::remove_dir_all(r.join("sys/class/net/eth0")).unwrap();
    let s = e.tick(at(5), 1005);
    assert!(!s.network.available);
    assert!(s.network.error.is_some());
    assert_eq!(s.network.rx_bps, 0.0);

    // and comes back with a lower counter: no bogus spike
    add_iface(r, "eth0", false, "up");
    set_counters(r, "eth0", 5, 5);
    e.tick(at(6), 1006);
    set_counters(r, "eth0", 105, 5);
    let s = e.tick(at(7), 1007);
    assert!(s.network.available);
    assert_eq!(s.network.rx_bps, 100.0);
}

#[test]
fn manual_interface_and_missing_interface() {
    let t = tempfile::tempdir().unwrap();
    let r = t.path();
    fake_system(r);
    add_iface(r, "wlan0", true, "up");
    let mut s = Settings::default();
    s.set("interface", "wlan0").unwrap();
    let mut e = engine(r, s);
    let snap = e.tick(Instant::now(), 1000);
    assert_eq!(snap.network.iface.as_deref(), Some("wlan0"));
    assert!(!snap.network.auto);
    assert_eq!(snap.network.info.unwrap().kind, "wifi");

    let mut s2 = e.settings().clone();
    s2.set("interface", "nope0").unwrap();
    e.apply_settings(s2);
    let snap = e.tick(Instant::now(), 1001);
    assert!(!snap.network.available);
    assert!(snap.network.error.unwrap().contains("nope0"));
}

#[test]
fn no_interface_at_all_is_reported_not_fatal() {
    let t = tempfile::tempdir().unwrap();
    let mut e = engine(t.path(), Settings::default());
    let snap = e.tick(Instant::now(), 1000);
    assert!(!snap.network.available);
    assert!(snap.network.iface.is_none());
    assert!(snap.resources.memory.is_none());
    assert!(snap.resources.cpu_pct.is_none());
}

#[test]
fn buckets_flow_into_database_and_totals_survive_restart() {
    let t = tempfile::tempdir().unwrap();
    let r = t.path();
    fake_system(r);
    let mut st = Settings::default();
    st.set("persist_interval_secs", "5").unwrap();
    let mut e = engine(r, st.clone());
    let b = Instant::now();
    let now = resmon::unix_now();

    set_counters(r, "eth0", 0, 0);
    e.tick(b, now);
    for i in 1..=6u64 {
        set_counters(r, "eth0", i * 1000, i * 100);
        write(r, "proc/stat", &format!("cpu  {} 0 100 700 100 0 0 0 0 0\n", 100 + i * 10));
        e.tick(b + Duration::from_secs(i), now + i as i64);
    }
    let flush = e.take_flush();
    assert_eq!(flush.net.len(), 1, "one closed 5 s bucket");
    assert_eq!(flush.net[0].secs, 5);
    assert_eq!(flush.net[0].rx_bytes, 5000);
    assert_eq!(flush.res.len(), 1);
    assert_eq!(flush.totals, vec![("eth0".to_string(), 6000, 600)]);

    let dbfile = t.path().join("h.db");
    let mut store = Store::open(&dbfile).unwrap();
    store.write_batch(&flush.net, &flush.res, &flush.totals).unwrap();
    assert_eq!(store.query_net(0).unwrap().len(), 1);
    assert_eq!(store.query_resources(0).unwrap().len(), 1);

    // "restart": lifetime totals continue from the stored value
    let totals = store.load_totals().unwrap();
    let paths = Paths { proc: r.join("proc"), sys: r.join("sys"), os_release: r.join("etc/os-release") };
    let mut e2 = Engine::new(paths, st, totals);
    set_counters(r, "eth0", 50_000, 0);
    e2.tick(b, now + 100);
    set_counters(r, "eth0", 50_500, 0);
    let s = e2.tick(b + Duration::from_secs(1), now + 101);
    assert_eq!(s.network.total_rx, 6000 + 500);
    assert_eq!(s.network.session_rx, 500);
}

#[test]
fn failed_flush_is_restored_and_pending_is_queryable() {
    let t = tempfile::tempdir().unwrap();
    let r = t.path();
    fake_system(r);
    let mut e = engine(r, Settings::default());
    let b = Instant::now();
    set_counters(r, "eth0", 0, 0);
    e.tick(b, 1000);
    for i in 1..=6u64 {
        set_counters(r, "eth0", i * 100, 0);
        e.tick(b + Duration::from_secs(i), 1000 + i as i64);
    }
    let f = e.take_flush();
    assert_eq!(f.net.len(), 1);
    e.restore_flush(f);
    assert_eq!(e.pending_net_since(0, 1006).len(), 2, "restored bucket + the one still filling");
    assert_eq!(e.take_flush().net.len(), 1, "restored data is flushed again");
}

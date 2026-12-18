//! Interface discovery from `/sys/class/net` and the routing table.

use serde::Serialize;
use std::collections::HashMap;
use std::ffi::CStr;
use std::fs;
use std::io;
use std::path::Path;

#[derive(Debug, Clone, PartialEq, Serialize)]
pub struct InterfaceInfo {
    pub name: String,
    /// `ethernet`, `wifi`, `virtual` or `other`.
    pub kind: String,
    /// `up`, `down`, `unknown`, ... (kernel operstate).
    pub state: String,
    pub mac: Option<String>,
    pub mtu: Option<u32>,
    /// Negotiated link speed in Mbit/s, when the driver reports one.
    pub speed_mbps: Option<u32>,
}

fn read_trim(p: impl AsRef<Path>) -> Option<String> {
    fs::read_to_string(p).ok().map(|s| s.trim().to_string()).filter(|s| !s.is_empty())
}

/// Read one interface's static info; `None` when it does not exist.
pub fn read_interface(sys_net: &Path, name: &str) -> Option<InterfaceInfo> {
    let dir = sys_net.join(name);
    if !dir.is_dir() {
        return None;
    }
    let canonical = fs::canonicalize(&dir).unwrap_or_else(|_| dir.clone());
    let kind = if dir.join("wireless").exists() || dir.join("phy80211").exists() {
        "wifi"
    } else if canonical.to_string_lossy().contains("/devices/virtual/") {
        "virtual"
    } else if read_trim(dir.join("type")).as_deref() == Some("1") {
        "ethernet"
    } else {
        "other"
    };
    // `speed` is -1 (or unreadable) for wifi / down links.
    let speed_mbps = read_trim(dir.join("speed")).and_then(|s| s.parse::<i64>().ok()).filter(|v| *v > 0).map(|v| v as u32);
    Some(InterfaceInfo {
        name: name.to_string(),
        kind: kind.into(),
        state: read_trim(dir.join("operstate")).unwrap_or_else(|| "unknown".into()),
        mac: read_trim(dir.join("address")).filter(|m| m != "00:00:00:00:00:00"),
        mtu: read_trim(dir.join("mtu")).and_then(|s| s.parse().ok()),
        speed_mbps,
    })
}

/// All interfaces except loopback, sorted by name.
pub fn list_interfaces(sys_net: &Path) -> Vec<InterfaceInfo> {
    let mut v: Vec<_> = fs::read_dir(sys_net)
        .into_iter()
        .flatten()
        .flatten()
        .filter_map(|e| e.file_name().into_string().ok())
        .filter(|n| n != "lo")
        .filter_map(|n| read_interface(sys_net, &n))
        .collect();
    v.sort_by(|a, b| a.name.cmp(&b.name));
    v
}

/// Interface owning the default route with the lowest metric (`/proc/net/route` format).
pub fn parse_default_route(content: &str) -> Option<String> {
    content
        .lines()
        .skip(1)
        .filter_map(|l| {
            let f: Vec<&str> = l.split_whitespace().collect();
            if f.len() < 8 {
                return None;
            }
            let flags = u32::from_str_radix(f[3], 16).ok()?;
            let metric: u32 = f[6].parse().ok()?;
            let mask = u32::from_str_radix(f[7], 16).ok()?;
            // RTF_UP (1), destination 0.0.0.0/0
            (f[1] == "00000000" && mask == 0 && flags & 1 == 1).then(|| (metric, f[0].to_string()))
        })
        .min_by_key(|(m, _)| *m)
        .map(|(_, n)| n)
}

/// Automatic selection: default-route interface if it is usable, otherwise the
/// first physical interface that is up (ethernet before wifi).
pub fn choose_auto(list: &[InterfaceInfo], default_route: Option<&str>) -> Option<String> {
    let usable = |i: &InterfaceInfo| i.state != "down" && i.state != "notpresent";
    if let Some(dr) = default_route
        && list.iter().any(|i| i.name == dr && usable(i)) {
            return Some(dr.to_string());
        }
    ["ethernet", "wifi"]
        .iter()
        .find_map(|k| list.iter().find(|i| i.kind == *k && i.state == "up"))
        .map(|i| i.name.clone())
}

/// Cumulative (rx_bytes, tx_bytes) for an interface.
pub fn read_counters(sys_net: &Path, name: &str) -> io::Result<(u64, u64)> {
    let stats = sys_net.join(name).join("statistics");
    let rd = |f: &str| -> io::Result<u64> {
        fs::read_to_string(stats.join(f))?
            .trim()
            .parse()
            .map_err(|e| io::Error::new(io::ErrorKind::InvalidData, e))
    };
    Ok((rd("rx_bytes")?, rd("tx_bytes")?))
}

/// First IPv4 address of every interface, via `getifaddrs(3)`.
pub fn ipv4_addresses() -> HashMap<String, String> {
    let mut out = HashMap::new();
    unsafe {
        let mut ifap: *mut libc::ifaddrs = std::ptr::null_mut();
        if libc::getifaddrs(&mut ifap) != 0 {
            return out;
        }
        let mut cur = ifap;
        while !cur.is_null() {
            let a = &*cur;
            if !a.ifa_addr.is_null() && (*a.ifa_addr).sa_family as i32 == libc::AF_INET {
                let sin = &*(a.ifa_addr as *const libc::sockaddr_in);
                let ip = std::net::Ipv4Addr::from(u32::from_be(sin.sin_addr.s_addr));
                let name = CStr::from_ptr(a.ifa_name).to_string_lossy().into_owned();
                out.entry(name).or_insert_with(|| ip.to_string());
            }
            cur = a.ifa_next;
        }
        libc::freeifaddrs(ifap);
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    const ROUTE: &str = "Iface\tDestination\tGateway \tFlags\tRefCnt\tUse\tMetric\tMask\tMTU\tWindow\tIRTT\n\
wlan0\t00000000\t0100A8C0\t0003\t0\t0\t600\t00000000\t0\t0\t0\n\
eth0\t00000000\t0100A8C0\t0003\t0\t0\t100\t00000000\t0\t0\t0\n\
eth0\t0000A8C0\t00000000\t0001\t0\t0\t100\t00FFFFFF\t0\t0\t0\n";

    #[test]
    fn default_route_picks_lowest_metric() {
        assert_eq!(parse_default_route(ROUTE).as_deref(), Some("eth0"));
        assert_eq!(parse_default_route("Iface\tDestination\n"), None);
        assert_eq!(parse_default_route(""), None);
    }

    fn info(name: &str, kind: &str, state: &str) -> InterfaceInfo {
        InterfaceInfo { name: name.into(), kind: kind.into(), state: state.into(), mac: None, mtu: None, speed_mbps: None }
    }

    #[test]
    fn auto_selection_rules() {
        let l = vec![info("docker0", "virtual", "up"), info("enp3s0", "ethernet", "down"), info("wlan0", "wifi", "up")];
        assert_eq!(choose_auto(&l, Some("wlan0")).as_deref(), Some("wlan0"));
        // default route points at a down/unknown interface -> fall back to physical up
        assert_eq!(choose_auto(&l, Some("enp3s0")).as_deref(), Some("wlan0"));
        assert_eq!(choose_auto(&l, None).as_deref(), Some("wlan0"));
        assert_eq!(choose_auto(&[info("docker0", "virtual", "up")], None), None);
        assert_eq!(choose_auto(&[], None), None);
    }

    fn fake(root: &Path, name: &str, files: &[(&str, &str)]) {
        let d = root.join(name);
        fs::create_dir_all(d.join("statistics")).unwrap();
        for (f, c) in files {
            fs::write(d.join(f), c).unwrap();
        }
    }

    #[test]
    fn reads_fake_sysfs() {
        let t = tempfile::tempdir().unwrap();
        fake(t.path(), "lo", &[("type", "772\n")]);
        fake(t.path(), "eth0", &[("type", "1\n"), ("operstate", "up\n"), ("address", "aa:bb:cc:dd:ee:ff\n"), ("mtu", "1500\n"), ("speed", "1000\n")]);
        fake(t.path(), "wlan0", &[("type", "1\n"), ("operstate", "down\n"), ("speed", "-1\n")]);
        fs::create_dir(t.path().join("wlan0/wireless")).unwrap();
        fs::write(t.path().join("eth0/statistics/rx_bytes"), "123\n").unwrap();
        fs::write(t.path().join("eth0/statistics/tx_bytes"), "456\n").unwrap();

        let l = list_interfaces(t.path());
        assert_eq!(l.iter().map(|i| i.name.as_str()).collect::<Vec<_>>(), ["eth0", "wlan0"]);
        assert_eq!(l[0].kind, "ethernet");
        assert_eq!(l[0].speed_mbps, Some(1000));
        assert_eq!(l[0].mtu, Some(1500));
        assert_eq!(l[1].kind, "wifi");
        assert_eq!(l[1].speed_mbps, None);
        assert_eq!(read_counters(t.path(), "eth0").unwrap(), (123, 456));
        assert!(read_counters(t.path(), "wlan0").is_err(), "missing counters -> error, not panic");
        assert!(read_counters(t.path(), "gone0").is_err());
        assert!(read_interface(t.path(), "gone0").is_none());
    }
}

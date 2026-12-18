//! Down-sampling of stored buckets into a bounded number of graph points.

use crate::db::{NetBucket, ResBucket};
use serde::Serialize;

#[derive(Debug, Clone, PartialEq, Serialize)]
pub struct NetPoint {
    pub t: i64,
    pub rx_bps: f64,
    pub tx_bps: f64,
}

#[derive(Debug, Clone, PartialEq, Serialize)]
pub struct ResPoint {
    pub t: i64,
    pub cpu_pct: f64,
    pub mem_pct: f64,
    pub swap_pct: f64,
    pub disk_read_bps: f64,
    pub disk_write_bps: f64,
}

fn slot_width(window: i64, max_points: usize) -> i64 {
    (window / max_points.max(1) as i64).max(1)
}

/// Group buckets into slots of equal width covering `[now-window, now]` and
/// report the time-weighted average rate per slot. Empty slots are omitted.
pub fn downsample_net(buckets: &[NetBucket], now: i64, window: i64, max_points: usize) -> Vec<NetPoint> {
    let start = now - window;
    let w = slot_width(window, max_points);
    let mut out: Vec<(i64, u64, u64, i64)> = Vec::new(); // slot, rx, tx, covered secs
    for b in buckets.iter().filter(|b| b.ts >= start && b.ts <= now) {
        let slot = (b.ts - start) / w;
        match out.last_mut() {
            Some(l) if l.0 == slot => {
                l.1 += b.rx_bytes;
                l.2 += b.tx_bytes;
                l.3 += b.secs as i64;
            }
            _ => out.push((slot, b.rx_bytes, b.tx_bytes, b.secs as i64)),
        }
    }
    out.into_iter()
        .map(|(slot, rx, tx, secs)| NetPoint { t: start + slot * w, rx_bps: rx as f64 / secs as f64, tx_bps: tx as f64 / secs as f64 })
        .collect()
}

pub fn downsample_resources(buckets: &[ResBucket], now: i64, window: i64, max_points: usize) -> Vec<ResPoint> {
    let start = now - window;
    let w = slot_width(window, max_points);
    // (slot, weight, cpu, mem, swap, dr, dw) – all weighted by bucket seconds
    let mut acc: Vec<(i64, f64, f64, f64, f64, f64, f64)> = Vec::new();
    for b in buckets.iter().filter(|b| b.ts >= start && b.ts <= now) {
        let slot = (b.ts - start) / w;
        let k = b.secs as f64;
        if acc.last().is_none_or(|l| l.0 != slot) {
            acc.push((slot, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0));
        }
        let l = acc.last_mut().unwrap();
        l.1 += k;
        l.2 += b.cpu_pct * k;
        l.3 += b.mem_pct * k;
        l.4 += b.swap_pct * k;
        l.5 += b.disk_read * k;
        l.6 += b.disk_write * k;
    }
    acc.into_iter()
        .map(|(slot, k, c, m, s, r, w_)| ResPoint {
            t: start + slot * w,
            cpu_pct: c / k,
            mem_pct: m / k,
            swap_pct: s / k,
            disk_read_bps: r / k,
            disk_write_bps: w_ / k,
        })
        .collect()
}

#[cfg(test)]
mod tests {
    use super::*;

    fn nb(ts: i64, rx: u64, tx: u64) -> NetBucket {
        NetBucket { ts, secs: 5, iface: "eth0".into(), rx_bytes: rx, tx_bytes: tx }
    }

    #[test]
    fn averages_within_slots() {
        // window 100s, 10 points -> 10 s slots; two 5 s buckets per slot
        let b = vec![nb(1000, 500, 50), nb(1005, 1500, 150), nb(1010, 1000, 0)];
        let p = downsample_net(&b, 1100, 100, 10);
        assert_eq!(p.len(), 2);
        assert_eq!(p[0].rx_bps, 200.0); // 2000 B / 10 s
        assert_eq!(p[0].tx_bps, 20.0);
        assert_eq!(p[1].rx_bps, 200.0); // 1000 B / 5 s
    }

    #[test]
    fn filters_outside_window_and_handles_empty() {
        let b = vec![nb(100, 1, 1), nb(1050, 100, 0)];
        let p = downsample_net(&b, 1100, 100, 100);
        assert_eq!(p.len(), 1);
        assert!(downsample_net(&[], 1100, 100, 10).is_empty());
        assert_eq!(downsample_net(&b, 1100, 100, 0).len(), 1, "max_points=0 must not divide by zero");
    }

    #[test]
    fn resources_weighted() {
        let r = |ts, cpu| ResBucket { ts, secs: 5, cpu_pct: cpu, mem_pct: 50.0, swap_pct: 0.0, disk_read: 0.0, disk_write: 0.0 };
        let p = downsample_resources(&[r(1000, 10.0), r(1005, 30.0)], 1100, 100, 10);
        assert_eq!(p.len(), 1);
        assert_eq!(p[0].cpu_pct, 20.0);
        assert_eq!(p[0].mem_pct, 50.0);
    }
}

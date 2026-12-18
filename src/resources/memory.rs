//! RAM and swap from `/proc/meminfo`.

use serde::Serialize;

#[derive(Debug, Clone, Copy, PartialEq, Serialize)]
pub struct MemInfo {
    pub mem_total: u64,
    pub mem_used: u64,
    pub mem_pct: f64,
    pub swap_total: u64,
    pub swap_used: u64,
    /// 0 when no swap is configured.
    pub swap_pct: f64,
}

fn field(src: &str, key: &str) -> Option<u64> {
    src.lines()
        .find_map(|l| l.strip_prefix(key)?.strip_prefix(':'))
        .and_then(|v| v.split_whitespace().next()?.parse::<u64>().ok())
        .map(|kb| kb * 1024)
}

pub fn parse_meminfo(src: &str) -> Option<MemInfo> {
    let total = field(src, "MemTotal")?;
    // MemAvailable is missing on kernels < 3.14; approximate then.
    let avail = field(src, "MemAvailable").or_else(|| {
        Some(field(src, "MemFree")? + field(src, "Buffers").unwrap_or(0) + field(src, "Cached").unwrap_or(0))
    })?;
    let used = total.saturating_sub(avail);
    let swap_total = field(src, "SwapTotal").unwrap_or(0);
    let swap_used = swap_total.saturating_sub(field(src, "SwapFree").unwrap_or(0));
    let pct = |u: u64, t: u64| if t == 0 { 0.0 } else { 100.0 * u as f64 / t as f64 };
    Some(MemInfo {
        mem_total: total,
        mem_used: used,
        mem_pct: pct(used, total),
        swap_total,
        swap_used,
        swap_pct: pct(swap_used, swap_total),
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn computes_used_from_available() {
        let m = parse_meminfo("MemTotal: 1000 kB\nMemFree: 100 kB\nMemAvailable: 400 kB\nSwapTotal: 200 kB\nSwapFree: 150 kB\n").unwrap();
        assert_eq!(m.mem_total, 1000 * 1024);
        assert_eq!(m.mem_used, 600 * 1024);
        assert!((m.mem_pct - 60.0).abs() < 1e-9);
        assert_eq!(m.swap_used, 50 * 1024);
        assert!((m.swap_pct - 25.0).abs() < 1e-9);
    }

    #[test]
    fn no_swap_and_legacy_kernel() {
        let m = parse_meminfo("MemTotal: 1000 kB\nMemFree: 100 kB\nBuffers: 100 kB\nCached: 100 kB\nSwapTotal: 0 kB\nSwapFree: 0 kB\n").unwrap();
        assert_eq!(m.mem_used, 700 * 1024);
        assert_eq!((m.swap_total, m.swap_pct), (0, 0.0));
        assert!(parse_meminfo("nonsense").is_none());
    }
}

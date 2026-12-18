//! Filesystem usage (statvfs) and block-device throughput (/proc/diskstats).

use std::collections::HashSet;
use std::ffi::CString;
use std::path::Path;
use std::time::Instant;

#[derive(Debug, Clone, PartialEq, serde::Serialize)]
pub struct DiskUsage {
    pub mount: String,
    pub total: u64,
    pub used: u64,
    pub available: u64,
    pub pct: f64,
}

/// Usage of the filesystem mounted at / containing `mount`. Mirrors `df`:
/// used = total - free, percent = used / (used + available).
pub fn disk_usage(mount: &str) -> Option<DiskUsage> {
    let c = CString::new(mount).ok()?;
    let mut s: libc::statvfs = unsafe { std::mem::zeroed() };
    if unsafe { libc::statvfs(c.as_ptr(), &mut s) } != 0 {
        return None;
    }
    let frsize = s.f_frsize as u64;
    let total = s.f_blocks as u64 * frsize;
    let used = (s.f_blocks as u64).saturating_sub(s.f_bfree as u64) * frsize;
    let available = s.f_bavail as u64 * frsize;
    let denom = used + available;
    Some(DiskUsage {
        mount: mount.into(),
        total,
        used,
        available,
        pct: if denom == 0 { 0.0 } else { 100.0 * used as f64 / denom as f64 },
    })
}

/// Whole physical-ish block devices from `/sys/block`, skipping virtual
/// stacking layers (loop, ram, zram, dm, md) so I/O is not double counted.
pub fn physical_devices(sys_block: &Path) -> HashSet<String> {
    std::fs::read_dir(sys_block)
        .into_iter()
        .flatten()
        .flatten()
        .filter_map(|e| e.file_name().into_string().ok())
        .filter(|n| !["loop", "ram", "zram", "dm-", "md", "sr", "fd", "nbd"].iter().any(|p| n.starts_with(p)))
        .collect()
}

/// Total (sectors read, sectors written) over the given devices.
pub fn parse_diskstats(src: &str, devices: &HashSet<String>) -> (u64, u64) {
    src.lines().fold((0, 0), |(r, w), l| {
        let f: Vec<&str> = l.split_whitespace().collect();
        if f.len() >= 10 && devices.contains(f[2]) {
            (r + f[5].parse().unwrap_or(0), w + f[9].parse().unwrap_or(0))
        } else {
            (r, w)
        }
    })
}

#[derive(Default)]
pub struct DiskIoCalc {
    prev: Option<(u64, u64, Instant)>,
}

impl DiskIoCalc {
    /// (read, write) bytes/s from sector counters (512-byte sectors).
    pub fn update(&mut self, sectors_r: u64, sectors_w: u64, now: Instant) -> Option<(f64, f64)> {
        let out = self.prev.and_then(|(pr, pw, at)| {
            let secs = now.saturating_duration_since(at).as_secs_f64();
            if secs <= 0.0 || sectors_r < pr || sectors_w < pw {
                return None; // device removed / counter reset
            }
            Some(((sectors_r - pr) as f64 * 512.0 / secs, (sectors_w - pw) as f64 * 512.0 / secs))
        });
        self.prev = Some((sectors_r, sectors_w, now));
        out
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::time::Duration;

    #[test]
    fn root_usage_is_sane() {
        let d = disk_usage("/").unwrap();
        assert!(d.total > 0 && d.used <= d.total && (0.0..=100.0).contains(&d.pct));
        assert!(disk_usage("/definitely/not/here").is_none());
    }

    #[test]
    fn diskstats_only_counts_selected_devices() {
        let src = "   8  0 sda 10 0 1000 5 20 0 2000 9 0 0 0\n   8  1 sda1 10 0 900 5 20 0 1900 9 0 0 0\n   7  0 loop0 1 0 50 0 0 0 0 0 0 0 0\n";
        let devs: HashSet<String> = ["sda".to_string()].into();
        assert_eq!(parse_diskstats(src, &devs), (1000, 2000));
        assert_eq!(parse_diskstats("", &devs), (0, 0));
    }

    #[test]
    fn io_rates() {
        let b = Instant::now();
        let mut c = DiskIoCalc::default();
        assert!(c.update(0, 0, b).is_none());
        let (r, w) = c.update(2048, 1024, b + Duration::from_secs(2)).unwrap();
        assert_eq!((r, w), (524_288.0, 262_144.0));
        assert!(c.update(1, 1, b + Duration::from_secs(3)).is_none());
    }
}

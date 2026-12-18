//! Human-readable units (binary steps of 1024, matching the reference implementation).

const RATE_UNITS: [&str; 4] = ["B/s", "KB/s", "MB/s", "GB/s"];
const SIZE_UNITS: [&str; 5] = ["B", "KB", "MB", "GB", "TB"];

fn scale(mut v: f64, max_idx: usize) -> (f64, usize) {
    let mut i = 0;
    while v >= 1024.0 && i < max_idx {
        v /= 1024.0;
        i += 1;
    }
    (v, i)
}

/// `12.40 MB/s`; bytes/s without decimals, everything else with two.
pub fn format_rate(bytes_per_sec: f64) -> String {
    let v = if bytes_per_sec.is_finite() { bytes_per_sec.max(0.0) } else { 0.0 };
    let (v, i) = scale(v, RATE_UNITS.len() - 1);
    if i == 0 { format!("{v:.0} {}", RATE_UNITS[0]) } else { format!("{v:.2} {}", RATE_UNITS[i]) }
}

/// `1.50 GB` style totals.
pub fn format_size(bytes: u64) -> String {
    let (v, i) = scale(bytes as f64, SIZE_UNITS.len() - 1);
    if i == 0 { format!("{v:.0} B") } else { format!("{v:.2} {}", SIZE_UNITS[i]) }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn rates_scale_through_units() {
        assert_eq!(format_rate(0.0), "0 B/s");
        assert_eq!(format_rate(1023.0), "1023 B/s");
        assert_eq!(format_rate(1024.0), "1.00 KB/s");
        assert_eq!(format_rate(12.4 * 1024.0 * 1024.0), "12.40 MB/s");
        assert_eq!(format_rate(3.0 * 1024f64.powi(3)), "3.00 GB/s");
        assert_eq!(format_rate(5000.0 * 1024f64.powi(3)), "5000.00 GB/s");
    }

    #[test]
    fn rates_tolerate_garbage() {
        assert_eq!(format_rate(-5.0), "0 B/s");
        assert_eq!(format_rate(f64::NAN), "0 B/s");
        assert_eq!(format_rate(f64::INFINITY), "0 B/s");
    }

    #[test]
    fn sizes() {
        assert_eq!(format_size(512), "512 B");
        assert_eq!(format_size(1536), "1.50 KB");
        assert_eq!(format_size(1u64 << 40), "1.00 TB");
    }
}

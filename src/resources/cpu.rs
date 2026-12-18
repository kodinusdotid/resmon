//! CPU utilisation from `/proc/stat` jiffies.

#[derive(Debug, Clone, Copy, PartialEq, Default)]
pub struct CpuTimes {
    pub busy: u64,
    pub total: u64,
}

/// Parse the aggregate `cpu ` line. idle = idle + iowait; guest time is already
/// included in user/nice so it is not added again.
pub fn parse_cpu_times(stat: &str) -> Option<CpuTimes> {
    let line = stat.lines().find(|l| l.starts_with("cpu "))?;
    let v: Vec<u64> = line.split_whitespace().skip(1).map(|x| x.parse().unwrap_or(0)).collect();
    if v.len() < 4 {
        return None;
    }
    let get = |i: usize| v.get(i).copied().unwrap_or(0);
    let idle = get(3) + get(4);
    let total = get(0) + get(1) + get(2) + get(3) + get(4) + get(5) + get(6) + get(7);
    Some(CpuTimes { busy: total.saturating_sub(idle), total })
}

pub fn count_cores(stat: &str) -> usize {
    stat.lines().filter(|l| l.starts_with("cpu") && l[3..].starts_with(|c: char| c.is_ascii_digit())).count()
}

#[derive(Default)]
pub struct CpuCalc {
    prev: Option<CpuTimes>,
}

impl CpuCalc {
    /// Utilisation 0..=100 since the previous call; `None` for the first call
    /// or when no jiffies elapsed.
    pub fn update(&mut self, now: CpuTimes) -> Option<f64> {
        let out = self.prev.and_then(|p| {
            let dt = now.total.checked_sub(p.total)?;
            let db = now.busy.checked_sub(p.busy)?;
            (dt > 0).then(|| (100.0 * db as f64 / dt as f64).clamp(0.0, 100.0))
        });
        self.prev = Some(now);
        out
    }
}

pub fn parse_model(cpuinfo: &str) -> Option<String> {
    cpuinfo
        .lines()
        .find(|l| l.starts_with("model name") || l.starts_with("Model") || l.starts_with("Hardware"))
        .and_then(|l| l.split_once(':'))
        .map(|(_, v)| v.trim().to_string())
}

pub fn parse_loadavg(s: &str) -> Option<[f64; 3]> {
    let mut it = s.split_whitespace().map(|x| x.parse::<f64>());
    Some([it.next()?.ok()?, it.next()?.ok()?, it.next()?.ok()?])
}

#[cfg(test)]
mod tests {
    use super::*;

    const STAT: &str = "cpu  100 0 100 700 100 0 0 0 0 0\ncpu0 50 0 50 350 50 0 0 0 0 0\ncpu1 50 0 50 350 50 0 0 0 0 0\nintr 1\n";

    #[test]
    fn parses_and_counts() {
        let t = parse_cpu_times(STAT).unwrap();
        assert_eq!(t, CpuTimes { busy: 200, total: 1000 });
        assert_eq!(count_cores(STAT), 2);
        assert!(parse_cpu_times("garbage").is_none());
    }

    #[test]
    fn utilisation() {
        let mut c = CpuCalc::default();
        assert!(c.update(CpuTimes { busy: 200, total: 1000 }).is_none());
        let u = c.update(CpuTimes { busy: 300, total: 1200 }).unwrap();
        assert!((u - 50.0).abs() < 1e-9);
        assert!(c.update(CpuTimes { busy: 300, total: 1200 }).is_none(), "no elapsed jiffies");
        assert!(c.update(CpuTimes { busy: 10, total: 20 }).is_none(), "counter went backwards");
    }

    #[test]
    fn model_and_load() {
        assert_eq!(parse_model("processor\t: 0\nmodel name\t: Foo CPU @ 3GHz\n").as_deref(), Some("Foo CPU @ 3GHz"));
        assert_eq!(parse_loadavg("0.10 0.20 0.30 1/200 999\n"), Some([0.1, 0.2, 0.3]));
        assert_eq!(parse_loadavg(""), None);
    }
}

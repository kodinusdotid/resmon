//! Speed calculation from monotonically increasing byte counters.

use std::time::Instant;

/// Result of one successful counter comparison.
#[derive(Debug, Clone, Copy, PartialEq)]
pub struct Delta {
    pub rx_bytes: u64,
    pub tx_bytes: u64,
    pub secs: f64,
}

impl Delta {
    pub fn rx_bps(&self) -> f64 {
        self.rx_bytes as f64 / self.secs
    }
    pub fn tx_bps(&self) -> f64 {
        self.tx_bytes as f64 / self.secs
    }
}

#[derive(Default)]
pub struct RateCalc {
    prev: Option<(String, u64, u64, Instant)>,
}

impl RateCalc {
    pub fn new() -> Self {
        Self::default()
    }

    /// Forget the baseline (interface vanished, or reads are failing).
    pub fn reset(&mut self) {
        self.prev = None;
    }

    /// Feed a new counter reading. Returns `None` for the first reading of an
    /// interface, after an interface switch, after a counter reset/wrap
    /// (counter went backwards) or when no time has elapsed; in every one of
    /// those cases the reading becomes the new baseline.
    pub fn update(&mut self, iface: &str, rx: u64, tx: u64, now: Instant) -> Option<Delta> {
        let out = match &self.prev {
            Some((name, prx, ptx, at)) if name == iface && rx >= *prx && tx >= *ptx => {
                let secs = now.saturating_duration_since(*at).as_secs_f64();
                (secs > 0.0).then(|| Delta { rx_bytes: rx - prx, tx_bytes: tx - ptx, secs })
            }
            _ => None,
        };
        self.prev = Some((iface.to_string(), rx, tx, now));
        out
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::time::Duration;

    fn t(base: Instant, ms: u64) -> Instant {
        base + Duration::from_millis(ms)
    }

    #[test]
    fn computes_rates_from_deltas() {
        let b = Instant::now();
        let mut r = RateCalc::new();
        assert!(r.update("eth0", 1000, 500, b).is_none(), "first sample is baseline only");
        let d = r.update("eth0", 3000, 1500, t(b, 2000)).unwrap();
        assert_eq!((d.rx_bytes, d.tx_bytes), (2000, 1000));
        assert_eq!(d.rx_bps(), 1000.0);
        assert_eq!(d.tx_bps(), 500.0);
    }

    #[test]
    fn uses_actual_elapsed_time() {
        let b = Instant::now();
        let mut r = RateCalc::new();
        r.update("eth0", 0, 0, b);
        let d = r.update("eth0", 1500, 0, t(b, 1500)).unwrap();
        assert!((d.rx_bps() - 1000.0).abs() < 1e-9);
    }

    #[test]
    fn counter_reset_is_skipped_then_recovers() {
        let b = Instant::now();
        let mut r = RateCalc::new();
        r.update("eth0", 10_000, 10_000, b);
        assert!(r.update("eth0", 100, 100, t(b, 1000)).is_none());
        let d = r.update("eth0", 600, 200, t(b, 2000)).unwrap();
        assert_eq!((d.rx_bytes, d.tx_bytes), (500, 100));
    }

    #[test]
    fn interface_switch_resets_baseline() {
        let b = Instant::now();
        let mut r = RateCalc::new();
        r.update("eth0", 1_000_000, 1_000_000, b);
        assert!(r.update("wlan0", 5, 5, t(b, 1000)).is_none(), "no bogus huge delta across interfaces");
        assert!(r.update("wlan0", 105, 5, t(b, 2000)).is_some());
    }

    #[test]
    fn explicit_reset_and_zero_elapsed() {
        let b = Instant::now();
        let mut r = RateCalc::new();
        r.update("eth0", 1, 1, b);
        assert!(r.update("eth0", 2, 2, b).is_none(), "zero elapsed time");
        r.reset();
        assert!(r.update("eth0", 3, 3, t(b, 1000)).is_none());
    }
}

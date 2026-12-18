//! Settings: validated, typed, persisted as key/value rows in SQLite.

use serde::Serialize;
use std::collections::HashMap;

pub const AUTO_INTERFACE: &str = "auto";

#[derive(Debug, Clone, PartialEq, Serialize)]
pub struct Settings {
    /// Sampling interval in milliseconds (500..=10000).
    pub refresh_ms: u64,
    /// `"auto"` or an interface name.
    pub interface: String,
    /// Default graph window in seconds (60..=86400).
    pub history_window_secs: u64,
    /// Days of history kept in SQLite (1..=365).
    pub retention_days: u64,
    /// Width of one persisted history bucket in seconds (1..=300).
    pub persist_interval_secs: u64,
    /// How often buffered history is written to disk (5..=600 s).
    pub flush_interval_secs: u64,
    /// Mount point reported as "disk usage".
    pub disk_mount: String,
    /// Persist resource (CPU/RAM/...) history in addition to traffic.
    pub record_resources: bool,
}

impl Default for Settings {
    fn default() -> Self {
        Self {
            refresh_ms: 1000,
            interface: AUTO_INTERFACE.into(),
            history_window_secs: 300,
            retention_days: 14,
            persist_interval_secs: 5,
            flush_interval_secs: 30,
            disk_mount: "/".into(),
            record_resources: true,
        }
    }
}

pub const KEYS: &[&str] = &[
    "refresh_ms",
    "interface",
    "history_window_secs",
    "retention_days",
    "persist_interval_secs",
    "flush_interval_secs",
    "disk_mount",
    "record_resources",
];

fn num(value: &str, lo: u64, hi: u64) -> Result<u64, String> {
    let n: u64 = value.trim().parse().map_err(|_| format!("'{value}' is not a number"))?;
    if (lo..=hi).contains(&n) {
        Ok(n)
    } else {
        Err(format!("{n} is out of range {lo}..={hi}"))
    }
}

impl Settings {
    /// Validate and apply one key. Unknown keys and bad values are rejected.
    pub fn set(&mut self, key: &str, value: &str) -> Result<(), String> {
        match key {
            "refresh_ms" => self.refresh_ms = num(value, 500, 10_000)?,
            "history_window_secs" => self.history_window_secs = num(value, 60, 86_400)?,
            "retention_days" => self.retention_days = num(value, 1, 365)?,
            "persist_interval_secs" => self.persist_interval_secs = num(value, 1, 300)?,
            "flush_interval_secs" => self.flush_interval_secs = num(value, 5, 600)?,
            "interface" => {
                let v = value.trim();
                let ok = v == AUTO_INTERFACE
                    || (!v.is_empty()
                        && v.len() <= 15
                        && v.chars().all(|c| c.is_ascii_alphanumeric() || "-_.:@".contains(c)));
                if !ok {
                    return Err(format!("'{value}' is not a valid interface name"));
                }
                self.interface = v.into();
            }
            "disk_mount" => {
                if !value.starts_with('/') || value.contains('\0') {
                    return Err("disk_mount must be an absolute path".into());
                }
                self.disk_mount = value.into();
            }
            "record_resources" => {
                self.record_resources = match value.trim() {
                    "true" | "1" => true,
                    "false" | "0" => false,
                    _ => return Err("record_resources must be true or false".into()),
                }
            }
            _ => return Err(format!("unknown setting '{key}'")),
        }
        Ok(())
    }

    /// Build settings from stored rows; invalid stored values fall back to defaults.
    pub fn from_map(map: &HashMap<String, String>) -> Self {
        let mut s = Self::default();
        for (k, v) in map {
            if let Err(e) = s.set(k, v) {
                tracing::warn!("ignoring stored setting {k}: {e}");
            }
        }
        s
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn defaults_are_valid() {
        let mut s = Settings::default();
        for k in KEYS {
            let v = match *k {
                "refresh_ms" => "1000",
                "interface" => "auto",
                "history_window_secs" => "300",
                "retention_days" => "14",
                "persist_interval_secs" => "5",
                "flush_interval_secs" => "30",
                "disk_mount" => "/",
                _ => "true",
            };
            s.set(k, v).unwrap();
        }
        assert_eq!(s, Settings::default());
    }

    #[test]
    fn rejects_bad_values() {
        let mut s = Settings::default();
        assert!(s.set("refresh_ms", "10").is_err());
        assert!(s.set("refresh_ms", "abc").is_err());
        assert!(s.set("interface", "../etc").is_err());
        assert!(s.set("interface", "").is_err());
        assert!(s.set("disk_mount", "relative").is_err());
        assert!(s.set("nope", "1").is_err());
        assert_eq!(s, Settings::default(), "failed sets must not mutate");
    }

    #[test]
    fn from_map_skips_invalid() {
        let mut m = HashMap::new();
        m.insert("refresh_ms".into(), "2000".into());
        m.insert("retention_days".into(), "0".into());
        let s = Settings::from_map(&m);
        assert_eq!(s.refresh_ms, 2000);
        assert_eq!(s.retention_days, 14);
    }
}

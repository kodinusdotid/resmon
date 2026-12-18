//! resmon: NetSpeed & Resource Monitor backend.
//!
//! Module map (see ARCHITECTURE.md):
//! * [`network`]    – interface discovery, byte-counter rate calculation, formatting
//! * [`resources`]  – CPU / memory / swap / disk / uptime / system info parsers
//! * [`monitoring`] – the sampling engine that combines the above into snapshots
//! * [`db`]         – SQLite persistence, migrations, retention
//! * [`config`]     – validated settings stored in SQLite
//! * [`dbus`]       – the `org.resmon.Monitor1` session-bus service

pub mod config;
pub mod db;
pub mod dbus;
pub mod monitoring;
pub mod network;
pub mod resources;

/// Well-known D-Bus name, object path and interface.
pub const BUS_NAME: &str = "org.resmon.Monitor";
pub const OBJECT_PATH: &str = "/org/resmon/Monitor";
pub const INTERFACE_NAME: &str = "org.resmon.Monitor1";

/// Seconds since the Unix epoch.
pub fn unix_now() -> i64 {
    std::time::SystemTime::now()
        .duration_since(std::time::UNIX_EPOCH)
        .map(|d| d.as_secs() as i64)
        .unwrap_or(0)
}

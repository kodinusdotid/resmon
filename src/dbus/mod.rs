//! `org.resmon.Monitor1` on the session bus.
//!
//! Payloads are JSON strings: it keeps the interface small and lets the GJS
//! frontend consume them with a single `JSON.parse`.

use crate::monitoring::service::Service;
use crate::OBJECT_PATH;
use std::sync::Arc;
use std::time::{Duration, Instant};
use zbus::fdo;
use zbus::object_server::SignalEmitter;

pub struct Monitor {
    svc: Arc<Service>,
}

fn to_json<T: serde::Serialize>(v: &T) -> fdo::Result<String> {
    serde_json::to_string(v).map_err(|e| fdo::Error::Failed(e.to_string()))
}

fn db_err(e: rusqlite::Error) -> fdo::Error {
    fdo::Error::Failed(format!("database error: {e}"))
}

#[zbus::interface(name = "org.resmon.Monitor1")]
impl Monitor {
    /// Latest sample as JSON (`{}` before the first sample exists).
    async fn get_snapshot(&self) -> fdo::Result<String> {
        match self.svc.snapshot() {
            Some(s) => to_json(&s),
            None => Ok("{}".into()),
        }
    }

    /// `[{t, rx_bps, tx_bps}, ...]` covering the last `window_secs`, at most `max_points` points.
    async fn get_network_history(&self, window_secs: u32, max_points: u32) -> fdo::Result<String> {
        let svc = self.svc.clone();
        let pts = tokio::task::spawn_blocking(move || svc.network_history(window_secs, max_points))
            .await
            .map_err(|e| fdo::Error::Failed(e.to_string()))?
            .map_err(db_err)?;
        to_json(&pts)
    }

    /// Same as `GetNetworkHistory` for the absolute span `[start, end]` (unix seconds).
    async fn get_network_history_range(&self, start: i64, end: i64, max_points: u32) -> fdo::Result<String> {
        let svc = self.svc.clone();
        let pts = tokio::task::spawn_blocking(move || svc.network_history_range(start, end, max_points))
            .await
            .map_err(|e| fdo::Error::Failed(e.to_string()))?
            .map_err(db_err)?;
        to_json(&pts)
    }

    /// `{rx_bytes, tx_bytes, covered_secs, peak_*_bps, avg_*_bps}` for `[start, end)`.
    async fn get_traffic_summary(&self, start: i64, end: i64) -> fdo::Result<String> {
        let svc = self.svc.clone();
        let s = tokio::task::spawn_blocking(move || svc.traffic_summary(start, end))
            .await
            .map_err(|e| fdo::Error::Failed(e.to_string()))?
            .map_err(db_err)?;
        to_json(&s)
    }

    /// `[{day: "YYYY-MM-DD", rx_bytes, tx_bytes}]`, oldest first, last `days` local days.
    async fn get_daily_usage(&self, days: u32) -> fdo::Result<String> {
        let svc = self.svc.clone();
        let d = tokio::task::spawn_blocking(move || svc.daily_usage(days))
            .await
            .map_err(|e| fdo::Error::Failed(e.to_string()))?
            .map_err(db_err)?;
        to_json(&d)
    }

    async fn get_resource_history(&self, window_secs: u32, max_points: u32) -> fdo::Result<String> {
        let svc = self.svc.clone();
        let pts = tokio::task::spawn_blocking(move || svc.resource_history(window_secs, max_points))
            .await
            .map_err(|e| fdo::Error::Failed(e.to_string()))?
            .map_err(db_err)?;
        to_json(&pts)
    }

    async fn get_interfaces(&self) -> fdo::Result<String> {
        to_json(&self.svc.interfaces())
    }

    async fn get_settings(&self) -> fdo::Result<String> {
        to_json(&self.svc.settings())
    }

    /// Validate, persist and apply one setting. Emits `SettingsChanged`.
    async fn set_setting(
        &self,
        key: &str,
        value: &str,
        #[zbus(signal_emitter)] emitter: SignalEmitter<'_>,
    ) -> fdo::Result<()> {
        let s = self.svc.set_setting(key, value).map_err(fdo::Error::InvalidArgs)?;
        Self::settings_changed(&emitter, to_json(&s)?).await.ok();
        Ok(())
    }

    #[zbus(signal)]
    pub async fn updated(emitter: &SignalEmitter<'_>, snapshot: String) -> zbus::Result<()>;

    #[zbus(signal)]
    pub async fn settings_changed(emitter: &SignalEmitter<'_>, settings: String) -> zbus::Result<()>;

    #[zbus(property)]
    async fn version(&self) -> String {
        env!("CARGO_PKG_VERSION").into()
    }

    /// False when the database could not be opened and history is memory-only.
    #[zbus(property)]
    async fn persistent(&self) -> bool {
        self.svc.is_persistent()
    }
}

/// Claim `bus_name` on the session bus and export the interface.
pub async fn serve(bus_name: &str, svc: Arc<Service>) -> zbus::Result<zbus::Connection> {
    zbus::connection::Builder::session()
        .name(bus_name.to_string())
        .serve_at(OBJECT_PATH, Monitor { svc })
        .build()
        .await
}

/// Sampling loop: tick, emit `Updated`, flush and prune on schedule.
/// Returns when `shutdown` resolves, or with an error if the bus connection is lost.
pub async fn run(
    conn: &zbus::Connection,
    svc: Arc<Service>,
    shutdown: impl std::future::Future<Output = ()>,
) -> anyhow::Result<()> {
    let iface_ref = conn.object_server().interface::<_, Monitor>(OBJECT_PATH).await?;
    tokio::pin!(shutdown);
    let mut last_flush = Instant::now();
    let mut last_prune = Instant::now() - Duration::from_secs(3600); // prune soon after start
    let mut emit_failures = 0u32;
    loop {
        let snap = svc.tick();
        match serde_json::to_string(&snap) {
            Ok(json) => match Monitor::updated(iface_ref.signal_emitter(), json).await {
                Ok(()) => emit_failures = 0,
                Err(e) => {
                    emit_failures += 1;
                    tracing::warn!("failed to emit Updated ({emit_failures}): {e}");
                    if emit_failures >= 5 {
                        anyhow::bail!("lost the D-Bus connection: {e}");
                    }
                }
            },
            Err(e) => tracing::error!("snapshot serialisation failed: {e}"),
        }

        let settings = svc.settings();
        if last_flush.elapsed() >= Duration::from_secs(settings.flush_interval_secs) {
            last_flush = Instant::now();
            let s = svc.clone();
            match tokio::task::spawn_blocking(move || s.flush(false)).await {
                Ok(Ok(_)) => {}
                Ok(Err(e)) => tracing::error!("history flush failed (will retry): {e}"),
                Err(e) => tracing::error!("flush task failed: {e}"),
            }
        }
        if last_prune.elapsed() >= Duration::from_secs(3600) {
            last_prune = Instant::now();
            let s = svc.clone();
            if let Ok(Err(e)) = tokio::task::spawn_blocking(move || s.prune()).await {
                tracing::error!("retention pruning failed: {e}");
            }
        }

        tokio::select! {
            _ = &mut shutdown => break,
            _ = tokio::time::sleep(Duration::from_millis(settings.refresh_ms)) => {}
            _ = svc.changed.notified() => {}
        }
    }
    let s = svc.clone();
    if let Ok(Err(e)) = tokio::task::spawn_blocking(move || s.flush(true)).await { tracing::error!("final flush failed: {e}") }
    Ok(())
}


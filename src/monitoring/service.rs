//! Transport-independent service object: owns the engine and the store and
//! implements every operation the D-Bus interface exposes.

use super::{downsample_net, downsample_resources, Engine, NetPoint, Paths, ResPoint, Snapshot};
use crate::config::Settings;
use crate::db::{DailyUsage, Store, Summary};
use crate::network::InterfaceInfo;
use crate::unix_now;
use std::sync::{Arc, Mutex, MutexGuard};
use std::time::Instant;
use tokio::sync::Notify;

pub struct Service {
    // Lock order when both are needed: store, then engine.
    store: Mutex<Store>,
    engine: Mutex<Engine>,
    last: Mutex<Option<Snapshot>>,
    /// Woken when settings change so the sampling loop re-reads its interval.
    pub changed: Notify,
}

fn lock<T>(m: &Mutex<T>) -> MutexGuard<'_, T> {
    m.lock().unwrap_or_else(|p| p.into_inner())
}

impl Service {
    pub fn new(store: Store, paths: Paths) -> Arc<Self> {
        let settings = match store.load_settings() {
            Ok(m) => Settings::from_map(&m),
            Err(e) => {
                tracing::error!("cannot load settings, using defaults: {e}");
                Settings::default()
            }
        };
        let totals = store.load_totals().unwrap_or_else(|e| {
            tracing::error!("cannot load totals: {e}");
            Default::default()
        });
        Arc::new(Self {
            store: Mutex::new(store),
            engine: Mutex::new(Engine::new(paths, settings, totals)),
            last: Mutex::new(None),
            changed: Notify::new(),
        })
    }

    pub fn settings(&self) -> Settings {
        lock(&self.engine).settings().clone()
    }

    pub fn is_persistent(&self) -> bool {
        lock(&self.store).is_persistent()
    }

    pub fn tick(&self) -> Snapshot {
        let snap = lock(&self.engine).tick(Instant::now(), unix_now());
        *lock(&self.last) = Some(snap.clone());
        snap
    }

    pub fn snapshot(&self) -> Option<Snapshot> {
        lock(&self.last).clone()
    }

    pub fn interfaces(&self) -> Vec<InterfaceInfo> {
        let mut e = lock(&self.engine);
        if e.interfaces().is_empty() {
            e.rescan();
        }
        e.interfaces().to_vec()
    }

    pub fn set_setting(&self, key: &str, value: &str) -> Result<Settings, String> {
        let mut next = self.settings();
        next.set(key, value)?;
        // Persist the normalised value; keep running even if the write fails.
        let stored = match key {
            "interface" => next.interface.clone(),
            _ => value.trim().to_string(),
        };
        if let Err(e) = lock(&self.store).save_setting(key, &stored) {
            tracing::error!("could not persist setting {key}: {e}");
        }
        lock(&self.engine).apply_settings(next.clone());
        self.changed.notify_one();
        Ok(next)
    }

    /// Write buffered history. On failure the data is kept for the next attempt.
    pub fn flush(&self, force_partial: bool) -> Result<usize, rusqlite::Error> {
        let mut store = lock(&self.store);
        let batch = {
            let mut e = lock(&self.engine);
            if force_partial {
                e.finalize(unix_now(), true);
            }
            e.take_flush()
        };
        if batch.is_empty() {
            return Ok(0);
        }
        let n = batch.net.len() + batch.res.len();
        match store.write_batch(&batch.net, &batch.res, &batch.totals) {
            Ok(()) => Ok(n),
            Err(e) => {
                lock(&self.engine).restore_flush(batch);
                Err(e)
            }
        }
    }

    /// Apply the retention policy.
    pub fn prune(&self) -> Result<usize, rusqlite::Error> {
        let days = self.settings().retention_days as i64;
        lock(&self.store).prune(unix_now() - days * 86_400)
    }

    pub fn network_history(&self, window_secs: u32, max_points: u32) -> Result<Vec<NetPoint>, rusqlite::Error> {
        let now = unix_now();
        let window = window_secs.clamp(10, 31 * 86_400) as i64;
        let since = now - window;
        let store = lock(&self.store);
        let mut rows = store.query_net(since)?;
        rows.extend(lock(&self.engine).pending_net_since(since, now));
        rows.sort_by_key(|b| b.ts);
        Ok(downsample_net(&rows, now, window, max_points.clamp(1, 2000) as usize))
    }

    pub fn resource_history(&self, window_secs: u32, max_points: u32) -> Result<Vec<ResPoint>, rusqlite::Error> {
        let now = unix_now();
        let window = window_secs.clamp(10, 31 * 86_400) as i64;
        let since = now - window;
        let store = lock(&self.store);
        let mut rows = store.query_resources(since)?;
        rows.extend(lock(&self.engine).pending_res_since(since));
        rows.sort_by_key(|b| b.ts);
        Ok(downsample_resources(&rows, now, window, max_points.clamp(1, 2000) as usize))
    }

    /// Like `network_history` but for an arbitrary `[start, end]` span (browsing the past).
    pub fn network_history_range(&self, start: i64, end: i64, max_points: u32) -> Result<Vec<NetPoint>, rusqlite::Error> {
        let end = end.max(start + 10);
        let store = lock(&self.store);
        let mut rows = store.query_net_range(start, end)?;
        let mut pending = lock(&self.engine).pending_net_since(start, unix_now());
        pending.retain(|b| b.ts < end);
        rows.extend(pending);
        rows.sort_by_key(|b| b.ts);
        Ok(downsample_net(&rows, end, end - start, max_points.clamp(1, 2000) as usize))
    }

    pub fn traffic_summary(&self, start: i64, end: i64) -> Result<Summary, rusqlite::Error> {
        let store = lock(&self.store);
        let db = store.summary(start, end)?;
        let mut pending = lock(&self.engine).pending_net_since(start, unix_now());
        pending.retain(|b| b.ts < end);
        Ok(db.merge(&Summary::from_buckets(&pending)))
    }

    /// Daily totals, oldest first, including data not yet flushed.
    pub fn daily_usage(&self, days: u32) -> Result<Vec<DailyUsage>, rusqlite::Error> {
        let days = days.clamp(1, 400);
        let store = lock(&self.store);
        let mut out = store.daily_usage(days)?;
        let now = unix_now();
        let pending = lock(&self.engine).pending_net_since(now - days as i64 * 86_400, now);
        for b in pending {
            let day = store.local_day(b.ts)?;
            match out.iter_mut().find(|d| d.day == day) {
                Some(d) => {
                    d.rx_bytes += b.rx_bytes;
                    d.tx_bytes += b.tx_bytes;
                }
                None => out.push(DailyUsage { day, rx_bytes: b.rx_bytes, tx_bytes: b.tx_bytes }),
            }
        }
        out.sort_by(|a, b| a.day.cmp(&b.day));
        Ok(out)
    }
}

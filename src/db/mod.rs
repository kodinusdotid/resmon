//! SQLite persistence layer.
//!
//! Writes are batched by the caller (one transaction per flush) to keep disk
//! activity low; WAL + `synchronous=NORMAL` is safe for monitoring history.

mod migrations;

use rusqlite::{params, Connection};
use std::collections::HashMap;
use std::path::{Path, PathBuf};

#[derive(Debug, Clone, PartialEq)]
pub struct NetBucket {
    pub ts: i64,
    pub secs: u32,
    pub iface: String,
    pub rx_bytes: u64,
    pub tx_bytes: u64,
}

#[derive(Debug, Clone, PartialEq)]
pub struct ResBucket {
    pub ts: i64,
    pub secs: u32,
    pub cpu_pct: f64,
    pub mem_pct: f64,
    pub swap_pct: f64,
    pub disk_read: f64,
    pub disk_write: f64,
}

/// Aggregate over a time range. Peaks are the highest *bucket-average* rate.
#[derive(Debug, Clone, Default, PartialEq, serde::Serialize)]
pub struct Summary {
    pub rx_bytes: u64,
    pub tx_bytes: u64,
    pub covered_secs: u64,
    pub peak_rx_bps: f64,
    pub peak_tx_bps: f64,
    pub avg_rx_bps: f64,
    pub avg_tx_bps: f64,
}

impl Summary {
    pub fn from_buckets(b: &[NetBucket]) -> Self {
        let mut s = Self::default();
        for x in b {
            s.rx_bytes += x.rx_bytes;
            s.tx_bytes += x.tx_bytes;
            s.covered_secs += x.secs as u64;
            let secs = x.secs.max(1) as f64;
            s.peak_rx_bps = s.peak_rx_bps.max(x.rx_bytes as f64 / secs);
            s.peak_tx_bps = s.peak_tx_bps.max(x.tx_bytes as f64 / secs);
        }
        s.finish()
    }

    pub fn merge(mut self, o: &Summary) -> Self {
        self.rx_bytes += o.rx_bytes;
        self.tx_bytes += o.tx_bytes;
        self.covered_secs += o.covered_secs;
        self.peak_rx_bps = self.peak_rx_bps.max(o.peak_rx_bps);
        self.peak_tx_bps = self.peak_tx_bps.max(o.peak_tx_bps);
        self.finish()
    }

    fn finish(mut self) -> Self {
        let d = self.covered_secs.max(1) as f64;
        self.avg_rx_bps = self.rx_bytes as f64 / d;
        self.avg_tx_bps = self.tx_bytes as f64 / d;
        self
    }
}

#[derive(Debug, Clone, PartialEq, serde::Serialize)]
pub struct DailyUsage {
    pub day: String,
    pub rx_bytes: u64,
    pub tx_bytes: u64,
}

/// Daily rollups are kept this long, independent of `retention_days`.
pub const DAILY_RETENTION_DAYS: i64 = 400;

pub struct Store {
    conn: Connection,
    persistent: bool,
}

/// `$XDG_DATA_HOME/resmon/resmon.db` (default `~/.local/share/resmon/resmon.db`).
pub fn default_db_path() -> PathBuf {
    let base = std::env::var_os("XDG_DATA_HOME")
        .map(PathBuf::from)
        .filter(|p| p.is_absolute())
        .or_else(|| std::env::var_os("HOME").map(|h| PathBuf::from(h).join(".local/share")))
        .unwrap_or_else(|| PathBuf::from("/tmp"));
    base.join("resmon").join("resmon.db")
}

impl Store {
    /// Open (creating and migrating) the database at `path`.
    /// A corrupt file is moved aside and replaced by a fresh database.
    pub fn open(path: &Path) -> rusqlite::Result<Self> {
        if let Some(dir) = path.parent() {
            let _ = std::fs::create_dir_all(dir);
        }
        match Self::open_inner(path) {
            Ok(s) => Ok(s),
            Err(e) if is_corruption(&e) => {
                let aside = path.with_extension(format!("db.corrupt-{}", crate::unix_now()));
                tracing::error!("database corrupt ({e}); moving to {}", aside.display());
                std::fs::rename(path, &aside).ok();
                Self::open_inner(path)
            }
            Err(e) => Err(e),
        }
    }

    fn open_inner(path: &Path) -> rusqlite::Result<Self> {
        let conn = Connection::open(path)?;
        conn.busy_timeout(std::time::Duration::from_secs(5))?;
        conn.pragma_update(None, "journal_mode", "WAL")?;
        conn.pragma_update(None, "synchronous", "NORMAL")?;
        let mut s = Self { conn, persistent: true };
        s.migrate()?;
        Ok(s)
    }

    /// In-memory database: used as a fallback when the file cannot be opened.
    pub fn open_memory() -> rusqlite::Result<Self> {
        let mut s = Self { conn: Connection::open_in_memory()?, persistent: false };
        s.migrate()?;
        Ok(s)
    }

    pub fn is_persistent(&self) -> bool {
        self.persistent
    }

    pub fn schema_version(&self) -> rusqlite::Result<usize> {
        self.conn.pragma_query_value(None, "user_version", |r| r.get::<_, i64>(0)).map(|v| v as usize)
    }

    fn migrate(&mut self) -> rusqlite::Result<()> {
        let current = self.schema_version()?;
        for (i, sql) in migrations::MIGRATIONS.iter().enumerate().skip(current) {
            let tx = self.conn.transaction()?;
            tx.execute_batch(sql)?;
            tx.pragma_update(None, "user_version", (i + 1) as i64)?;
            tx.commit()?;
            tracing::info!("applied database migration v{}", i + 1);
        }
        Ok(())
    }

    // ---- settings ----

    pub fn load_settings(&self) -> rusqlite::Result<HashMap<String, String>> {
        let mut st = self.conn.prepare_cached("SELECT key, value FROM settings")?;
        let rows = st.query_map([], |r| Ok((r.get::<_, String>(0)?, r.get::<_, String>(1)?)))?;
        rows.collect()
    }

    pub fn save_setting(&self, key: &str, value: &str) -> rusqlite::Result<()> {
        self.conn.execute(
            "INSERT INTO settings(key, value) VALUES(?1, ?2)
             ON CONFLICT(key) DO UPDATE SET value = excluded.value",
            params![key, value],
        )?;
        Ok(())
    }

    // ---- totals ----

    pub fn load_totals(&self) -> rusqlite::Result<HashMap<String, (u64, u64)>> {
        let mut st = self.conn.prepare_cached("SELECT iface, rx_bytes, tx_bytes FROM net_totals")?;
        let rows = st.query_map([], |r| {
            Ok((r.get::<_, String>(0)?, (r.get::<_, i64>(1)? as u64, r.get::<_, i64>(2)? as u64)))
        })?;
        rows.collect()
    }

    // ---- batched writes ----

    /// Persist buffered buckets and absolute totals in a single transaction.
    pub fn write_batch(
        &mut self,
        net: &[NetBucket],
        res: &[ResBucket],
        totals: &[(String, u64, u64)],
    ) -> rusqlite::Result<()> {
        if net.is_empty() && res.is_empty() && totals.is_empty() {
            return Ok(());
        }
        let tx = self.conn.transaction()?;
        {
            let mut st = tx.prepare_cached(
                "INSERT INTO net_history(ts, secs, iface, rx_bytes, tx_bytes) VALUES(?1,?2,?3,?4,?5)",
            )?;
            for b in net {
                st.execute(params![b.ts, b.secs, b.iface, b.rx_bytes as i64, b.tx_bytes as i64])?;
            }
            let mut st = tx.prepare_cached(
                "INSERT INTO resource_history(ts, secs, cpu_pct, mem_pct, swap_pct, disk_read, disk_write)
                 VALUES(?1,?2,?3,?4,?5,?6,?7)",
            )?;
            for b in res {
                st.execute(params![b.ts, b.secs, b.cpu_pct, b.mem_pct, b.swap_pct, b.disk_read, b.disk_write])?;
            }
            let mut st = tx.prepare_cached(
                "INSERT INTO net_totals(iface, rx_bytes, tx_bytes, updated_at) VALUES(?1,?2,?3,?4)
                 ON CONFLICT(iface) DO UPDATE SET rx_bytes=excluded.rx_bytes,
                   tx_bytes=excluded.tx_bytes, updated_at=excluded.updated_at",
            )?;
            let mut daily = tx.prepare_cached(
                "INSERT INTO net_daily(day, iface, rx_bytes, tx_bytes)
                 VALUES(date(?1, 'unixepoch', 'localtime'), ?2, ?3, ?4)
                 ON CONFLICT(day, iface) DO UPDATE SET
                   rx_bytes = rx_bytes + excluded.rx_bytes, tx_bytes = tx_bytes + excluded.tx_bytes",
            )?;
            for b in net {
                daily.execute(params![b.ts, b.iface, b.rx_bytes as i64, b.tx_bytes as i64])?;
            }
            let now = crate::unix_now();
            for (iface, rx, tx_) in totals {
                st.execute(params![iface, *rx as i64, *tx_ as i64, now])?;
            }
        }
        tx.commit()
    }

    // ---- queries ----

    pub fn query_net(&self, since: i64) -> rusqlite::Result<Vec<NetBucket>> {
        let mut st = self.conn.prepare_cached(
            "SELECT ts, secs, iface, rx_bytes, tx_bytes FROM net_history WHERE ts >= ?1 ORDER BY ts",
        )?;
        let rows = st.query_map([since], |r| {
            Ok(NetBucket {
                ts: r.get(0)?,
                secs: r.get(1)?,
                iface: r.get(2)?,
                rx_bytes: r.get::<_, i64>(3)? as u64,
                tx_bytes: r.get::<_, i64>(4)? as u64,
            })
        })?;
        rows.collect()
    }

    /// Buckets starting in `[since, until)`.
    pub fn query_net_range(&self, since: i64, until: i64) -> rusqlite::Result<Vec<NetBucket>> {
        Ok(self.query_net(since)?.into_iter().filter(|b| b.ts < until).collect())
    }

    pub fn summary(&self, since: i64, until: i64) -> rusqlite::Result<Summary> {
        let s = self.conn.query_row(
            "SELECT COALESCE(SUM(rx_bytes),0), COALESCE(SUM(tx_bytes),0), COALESCE(SUM(secs),0),
                    COALESCE(MAX(rx_bytes * 1.0 / MAX(secs,1)),0), COALESCE(MAX(tx_bytes * 1.0 / MAX(secs,1)),0)
             FROM net_history WHERE ts >= ?1 AND ts < ?2",
            [since, until],
            |r| {
                Ok(Summary {
                    rx_bytes: r.get::<_, i64>(0)? as u64,
                    tx_bytes: r.get::<_, i64>(1)? as u64,
                    covered_secs: r.get::<_, i64>(2)? as u64,
                    peak_rx_bps: r.get(3)?,
                    peak_tx_bps: r.get(4)?,
                    ..Default::default()
                })
            },
        )?;
        Ok(s.merge(&Summary::default()))
    }

    /// Per-day totals for the last `days` local calendar days (today included), oldest first.
    pub fn daily_usage(&self, days: u32) -> rusqlite::Result<Vec<DailyUsage>> {
        let mut st = self.conn.prepare_cached(
            "SELECT day, SUM(rx_bytes), SUM(tx_bytes) FROM net_daily
             WHERE day >= date('now', 'localtime', ?1) GROUP BY day ORDER BY day",
        )?;
        let rows = st.query_map([format!("-{} days", days.max(1) - 1)], |r| {
            Ok(DailyUsage { day: r.get(0)?, rx_bytes: r.get::<_, i64>(1)? as u64, tx_bytes: r.get::<_, i64>(2)? as u64 })
        })?;
        rows.collect()
    }

    /// Local calendar date (`YYYY-MM-DD`) of a unix timestamp, as SQLite sees the local zone.
    pub fn local_day(&self, ts: i64) -> rusqlite::Result<String> {
        self.conn.query_row("SELECT date(?1, 'unixepoch', 'localtime')", [ts], |r| r.get(0))
    }

    pub fn query_resources(&self, since: i64) -> rusqlite::Result<Vec<ResBucket>> {
        let mut st = self.conn.prepare_cached(
            "SELECT ts, secs, cpu_pct, mem_pct, swap_pct, disk_read, disk_write
             FROM resource_history WHERE ts >= ?1 ORDER BY ts",
        )?;
        let rows = st.query_map([since], |r| {
            Ok(ResBucket {
                ts: r.get(0)?,
                secs: r.get(1)?,
                cpu_pct: r.get(2)?,
                mem_pct: r.get(3)?,
                swap_pct: r.get(4)?,
                disk_read: r.get(5)?,
                disk_write: r.get(6)?,
            })
        })?;
        rows.collect()
    }

    /// Delete history older than `cutoff`. Returns the number of rows removed.
    pub fn prune(&self, cutoff: i64) -> rusqlite::Result<usize> {
        let a = self.conn.execute("DELETE FROM net_history WHERE ts < ?1", [cutoff])?;
        let b = self.conn.execute("DELETE FROM resource_history WHERE ts < ?1", [cutoff])?;
        let c = self.conn.execute(
            "DELETE FROM net_daily WHERE day < date('now', 'localtime', ?1)",
            [format!("-{DAILY_RETENTION_DAYS} days")],
        )?;
        Ok(a + b + c)
    }
}

fn is_corruption(e: &rusqlite::Error) -> bool {
    matches!(
        e,
        rusqlite::Error::SqliteFailure(f, _)
            if matches!(f.code, rusqlite::ErrorCode::DatabaseCorrupt | rusqlite::ErrorCode::NotADatabase)
    )
}

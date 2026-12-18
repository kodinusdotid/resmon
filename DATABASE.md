# Database

SQLite 3 (bundled via `rusqlite`), file `$XDG_DATA_HOME/resmon/resmon.db`
(default `~/.local/share/resmon/resmon.db`; override with `RESMON_DB`).
Pragmas: `journal_mode=WAL`, `synchronous=NORMAL`, `busy_timeout=5s`.

## Schema (version 2)

```sql
CREATE TABLE settings (key TEXT PRIMARY KEY, value TEXT NOT NULL) WITHOUT ROWID;

CREATE TABLE net_history (          -- one row per closed bucket
  ts INTEGER NOT NULL,              -- bucket start, unix seconds
  secs INTEGER NOT NULL,            -- bucket length (≈ persist_interval_secs)
  iface TEXT NOT NULL,
  rx_bytes INTEGER NOT NULL,        -- bytes received in the bucket
  tx_bytes INTEGER NOT NULL);
CREATE INDEX idx_net_history_ts ON net_history(ts);

CREATE TABLE resource_history (     -- averages over the bucket
  ts INTEGER NOT NULL, secs INTEGER NOT NULL,
  cpu_pct REAL NOT NULL, mem_pct REAL NOT NULL, swap_pct REAL NOT NULL,
  disk_read REAL NOT NULL, disk_write REAL NOT NULL);   -- bytes/s
CREATE INDEX idx_resource_history_ts ON resource_history(ts);

CREATE TABLE net_totals (           -- lifetime counters per interface
  iface TEXT PRIMARY KEY, rx_bytes INTEGER NOT NULL, tx_bytes INTEGER NOT NULL,
  updated_at INTEGER NOT NULL) WITHOUT ROWID;
```

-- added in v2: per-local-day rollup, kept 400 days regardless of retention_days
CREATE TABLE net_daily (day TEXT NOT NULL, iface TEXT NOT NULL,
  rx_bytes INTEGER NOT NULL, tx_bytes INTEGER NOT NULL, PRIMARY KEY (day, iface)) WITHOUT ROWID;
```

`net_daily` is upserted in the same transaction as each flush (day = `date(ts,'unixepoch','localtime')`), so the History tab's
"Daily usage" survives raw-bucket pruning. Migration v2 back-fills it from existing `net_history`.

```text
Settings and monitoring preferences are rows in `settings` (see keys in ARCHITECTURE.md). Invalid
stored values are ignored (defaults used) and logged, so a hand-edited row cannot break start-up.

## Writes

* Samples are aggregated in memory into buckets (`persist_interval_secs`, default 5 s).
* Closed buckets are written **in one transaction every `flush_interval_secs`** (default 30 s) together with the
  updated absolute totals (`INSERT … ON CONFLICT DO UPDATE`). That is ≈ 1 transaction / 30 s, ≈ 6 + 6 inserts.
* Prepared statements are cached; the history index is on `ts` only (queries are time-range scans).
* A failed transaction is retried with the next flush (bounded buffer).
* Shutdown flushes everything including partial buckets.

## Reads

`GetNetworkHistory`: `SELECT … WHERE ts >= ? ORDER BY ts`, then unflushed in-memory buckets are appended and
the lot is averaged into ≤ N slots (time-weighted by `secs`) – done in Rust, off the async threads (`spawn_blocking`).

## Retention

Hourly `DELETE … WHERE ts < now - retention_days*86400` on both history tables (default 14 days ≈ 240 k rows
per table at 5 s buckets, ≈ 10 MB). `net_totals` and `settings` are never pruned.

## Migrations

`src/db/migrations.rs` holds an ordered list of SQL scripts. On open, every script with index ≥
`PRAGMA user_version` runs in its own transaction and bumps `user_version`. To change the schema **append** a
new script; never edit an applied one. Tests: `tests/db.rs` (`migrations_are_applied_once_and_idempotent`).

## Failure handling

* Open fails (permissions, read-only FS): daemon continues with an in-memory database, property `Persistent = false`.
* File is not a database / corrupt: renamed to `resmon.db.corrupt-<unix-ts>` and recreated.
* Inspect: `sqlite3 ~/.local/share/resmon/resmon.db 'select count(*) from net_history'`.

//! Ordered schema migrations, tracked with `PRAGMA user_version`.
//! Append new entries; never edit an applied one.

pub const MIGRATIONS: &[&str] = &[
    // v1: initial schema
    "
    CREATE TABLE settings (
        key   TEXT PRIMARY KEY,
        value TEXT NOT NULL
    ) WITHOUT ROWID;

    CREATE TABLE net_history (
        ts       INTEGER NOT NULL,   -- bucket start, unix seconds
        secs     INTEGER NOT NULL,   -- bucket length in seconds
        iface    TEXT    NOT NULL,
        rx_bytes INTEGER NOT NULL,
        tx_bytes INTEGER NOT NULL
    );
    CREATE INDEX idx_net_history_ts ON net_history(ts);

    CREATE TABLE resource_history (
        ts          INTEGER NOT NULL,
        secs        INTEGER NOT NULL,
        cpu_pct     REAL    NOT NULL,
        mem_pct     REAL    NOT NULL,
        swap_pct    REAL    NOT NULL,
        disk_read   REAL    NOT NULL, -- bytes/s average
        disk_write  REAL    NOT NULL
    );
    CREATE INDEX idx_resource_history_ts ON resource_history(ts);

    CREATE TABLE net_totals (
        iface      TEXT PRIMARY KEY,
        rx_bytes   INTEGER NOT NULL,
        tx_bytes   INTEGER NOT NULL,
        updated_at INTEGER NOT NULL
    ) WITHOUT ROWID;
    ",
    // v2: per-day rollup kept long after raw buckets are pruned
    "
    CREATE TABLE net_daily (
        day      TEXT NOT NULL,      -- local calendar date, YYYY-MM-DD
        iface    TEXT NOT NULL,
        rx_bytes INTEGER NOT NULL,
        tx_bytes INTEGER NOT NULL,
        PRIMARY KEY (day, iface)
    ) WITHOUT ROWID;
    INSERT INTO net_daily(day, iface, rx_bytes, tx_bytes)
        SELECT date(ts, 'unixepoch', 'localtime'), iface, SUM(rx_bytes), SUM(tx_bytes)
        FROM net_history GROUP BY 1, 2;
    ",
];

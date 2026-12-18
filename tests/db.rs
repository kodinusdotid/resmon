use resmon::config::Settings;
use resmon::db::{NetBucket, ResBucket, Store};

fn nb(ts: i64) -> NetBucket {
    NetBucket { ts, secs: 5, iface: "eth0".into(), rx_bytes: 10, tx_bytes: 20 }
}

#[test]
fn migrations_are_applied_once_and_idempotent() {
    let t = tempfile::tempdir().unwrap();
    let p = t.path().join("a/b/c.db"); // parent dirs are created
    {
        let s = Store::open(&p).unwrap();
        assert_eq!(s.schema_version().unwrap(), 2);
        assert!(s.is_persistent());
    }
    let s = Store::open(&p).unwrap();
    assert_eq!(s.schema_version().unwrap(), 2);
}

#[test]
fn settings_roundtrip_and_upsert() {
    let s = Store::open_memory().unwrap();
    assert!(!s.is_persistent());
    s.save_setting("refresh_ms", "2000").unwrap();
    s.save_setting("refresh_ms", "3000").unwrap();
    s.save_setting("interface", "wlan0").unwrap();
    let m = s.load_settings().unwrap();
    let cfg = Settings::from_map(&m);
    assert_eq!(cfg.refresh_ms, 3000);
    assert_eq!(cfg.interface, "wlan0");
}

#[test]
fn batch_insert_query_and_retention() {
    let mut s = Store::open_memory().unwrap();
    let res = ResBucket { ts: 100, secs: 5, cpu_pct: 1.0, mem_pct: 2.0, swap_pct: 3.0, disk_read: 4.0, disk_write: 5.0 };
    s.write_batch(&[nb(100), nb(200), nb(300)], std::slice::from_ref(&res), &[("eth0".into(), 1, 2)]).unwrap();
    s.write_batch(&[], &[], &[("eth0".into(), 5, 6)]).unwrap();
    assert_eq!(s.query_net(0).unwrap().len(), 3);
    assert_eq!(s.query_net(250).unwrap(), vec![nb(300)]);
    assert_eq!(s.query_resources(0).unwrap(), vec![res]);
    assert_eq!(s.load_totals().unwrap()["eth0"], (5, 6), "totals are absolute upserts");

    assert_eq!(s.prune(250).unwrap(), 4, "two net rows + one resource row + the expired 1970 daily row");
    assert_eq!(s.query_net(0).unwrap().len(), 1);
    assert_eq!(s.prune(250).unwrap(), 0);
}

#[test]
fn empty_batch_is_a_noop() {
    let mut s = Store::open_memory().unwrap();
    s.write_batch(&[], &[], &[]).unwrap();
}

#[test]
fn corrupt_database_is_moved_aside() {
    let t = tempfile::tempdir().unwrap();
    let p = t.path().join("bad.db");
    std::fs::write(&p, b"this is definitely not an sqlite database, just text padding.....................").unwrap();
    let mut s = Store::open(&p).unwrap();
    s.write_batch(&[nb(1)], &[], &[]).unwrap();
    let aside = std::fs::read_dir(t.path()).unwrap().flatten().any(|e| e.file_name().to_string_lossy().contains("corrupt"));
    assert!(aside, "corrupt file kept for inspection");
}

#[test]
fn unwritable_location_errors_so_caller_can_fall_back() {
    assert!(Store::open(std::path::Path::new("/proc/nope/x.db")).is_err());
}

#[test]
fn daily_rollup_summary_and_range_queries() {
    let mut s = Store::open_memory().unwrap();
    let now = resmon::unix_now();
    let mk = |ts: i64, rx: u64| NetBucket { ts, secs: 5, iface: "eth0".into(), rx_bytes: rx, tx_bytes: rx / 10 };
    // today (two buckets, two flushes -> upsert must add) and ~3 days ago
    s.write_batch(&[mk(now - 100, 1000)], &[], &[]).unwrap();
    s.write_batch(&[mk(now - 50, 3000), mk(now - 3 * 86_400, 500)], &[], &[]).unwrap();

    let d = s.daily_usage(7).unwrap();
    assert_eq!(d.len(), 2, "{d:?}");
    assert_eq!(d.last().unwrap().rx_bytes, 4000);
    assert_eq!(d.last().unwrap().tx_bytes, 400);
    assert_eq!(d.last().unwrap().day, s.local_day(now).unwrap());
    assert_eq!(s.daily_usage(2).unwrap().len(), 1, "window limits the days returned");

    let sum = s.summary(now - 200, now + 1).unwrap();
    assert_eq!((sum.rx_bytes, sum.tx_bytes, sum.covered_secs), (4000, 400, 10));
    assert_eq!(sum.peak_rx_bps, 600.0);
    assert_eq!(sum.avg_rx_bps, 400.0);
    assert_eq!(s.summary(0, 1).unwrap(), Default::default());

    assert_eq!(s.query_net_range(now - 200, now - 60).unwrap().len(), 1);
}

#[test]
fn migration_v2_backfills_daily_from_existing_history() {
    let t = tempfile::tempdir().unwrap();
    let p = t.path().join("old.db");
    {
        let c = rusqlite::Connection::open(&p).unwrap();
        c.execute_batch(
            "CREATE TABLE settings (key TEXT PRIMARY KEY, value TEXT NOT NULL) WITHOUT ROWID;
             CREATE TABLE net_history (ts INTEGER NOT NULL, secs INTEGER NOT NULL, iface TEXT NOT NULL,
                                       rx_bytes INTEGER NOT NULL, tx_bytes INTEGER NOT NULL);
             CREATE TABLE resource_history (ts INTEGER);
             CREATE TABLE net_totals (iface TEXT PRIMARY KEY, rx_bytes INTEGER, tx_bytes INTEGER, updated_at INTEGER);
             PRAGMA user_version = 1;",
        )
        .unwrap();
        let now = resmon::unix_now();
        c.execute("INSERT INTO net_history VALUES (?1, 5, 'eth0', 700, 70), (?2, 5, 'eth0', 300, 30)", [now - 20, now - 10]).unwrap();
    }
    let s = Store::open(&p).unwrap();
    assert_eq!(s.schema_version().unwrap(), 2);
    let d = s.daily_usage(2).unwrap();
    assert_eq!(d.iter().map(|x| x.rx_bytes).sum::<u64>(), 1000);
}

#[test]
fn prune_keeps_daily_rollup() {
    let mut s = Store::open_memory().unwrap();
    let now = resmon::unix_now();
    s.write_batch(&[NetBucket { ts: now - 10 * 86_400, secs: 5, iface: "e".into(), rx_bytes: 9, tx_bytes: 9 }], &[], &[]).unwrap();
    s.prune(now - 86_400).unwrap();
    assert!(s.query_net(0).unwrap().is_empty(), "raw bucket pruned");
    assert_eq!(s.daily_usage(30).unwrap()[0].rx_bytes, 9, "daily total survives raw retention");
}

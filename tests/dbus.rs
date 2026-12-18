//! End-to-end: real daemon task on the session bus, queried through a zbus proxy.
//! Skipped (with a message) when no session bus is available.

use resmon::db::Store;
use resmon::monitoring::{service::Service, Paths};
use resmon::{dbus, OBJECT_PATH};
use std::time::Duration;

#[zbus::proxy(interface = "org.resmon.Monitor1", default_path = "/org/resmon/Monitor")]
trait Monitor {
    fn get_snapshot(&self) -> zbus::Result<String>;
    fn get_network_history(&self, window: u32, points: u32) -> zbus::Result<String>;
    fn get_resource_history(&self, window: u32, points: u32) -> zbus::Result<String>;
    fn get_network_history_range(&self, start: i64, end: i64, points: u32) -> zbus::Result<String>;
    fn get_traffic_summary(&self, start: i64, end: i64) -> zbus::Result<String>;
    fn get_daily_usage(&self, days: u32) -> zbus::Result<String>;
    fn get_interfaces(&self) -> zbus::Result<String>;
    fn get_settings(&self) -> zbus::Result<String>;
    fn set_setting(&self, key: &str, value: &str) -> zbus::Result<()>;
    #[zbus(signal)]
    fn updated(&self, snapshot: String) -> zbus::Result<()>;
    #[zbus(property)]
    fn version(&self) -> zbus::Result<String>;
}

#[tokio::test(flavor = "multi_thread", worker_threads = 2)]
async fn service_roundtrip_over_session_bus() {
    if std::env::var_os("DBUS_SESSION_BUS_ADDRESS").is_none() {
        eprintln!("SKIPPED: no session bus");
        return;
    }
    use futures_lite::StreamExt;
    let name = format!("org.resmon.Test{}", std::process::id());
    let svc = Service::new(Store::open_memory().unwrap(), Paths::default());
    svc.set_setting("refresh_ms", "500").unwrap();
    let conn = dbus::serve(&name, svc.clone()).await.expect("claim name");
    let (tx, rx) = tokio::sync::oneshot::channel::<()>();
    let c2 = conn.clone();
    let s2 = svc.clone();
    let task = tokio::spawn(async move { dbus::run(&c2, s2, async { rx.await.ok(); }).await });

    let client = zbus::Connection::session().await.unwrap();
    let proxy = MonitorProxy::builder(&client).destination(name.clone()).path(OBJECT_PATH).build().await.unwrap();

    // signal delivery
    let mut stream = proxy.receive_updated().await.unwrap();
    let sig = tokio::time::timeout(Duration::from_secs(5), stream.next()).await.expect("Updated signal").unwrap();
    let v: serde_json::Value = serde_json::from_str(&sig.args().unwrap().snapshot).unwrap();
    assert!(v["network"].is_object() && v["resources"].is_object());

    // methods
    let snap: serde_json::Value = serde_json::from_str(&proxy.get_snapshot().await.unwrap()).unwrap();
    assert!(snap["ts"].as_i64().unwrap() > 0);
    assert!(serde_json::from_str::<serde_json::Value>(&proxy.get_interfaces().await.unwrap()).unwrap().is_array());
    assert!(serde_json::from_str::<serde_json::Value>(&proxy.get_network_history(300, 100).await.unwrap()).unwrap().is_array());
    assert!(serde_json::from_str::<serde_json::Value>(&proxy.get_resource_history(300, 100).await.unwrap()).unwrap().is_array());
    let now = resmon::unix_now();
    let r = proxy.get_network_history_range(now - 3600, now, 60).await.unwrap();
    assert!(serde_json::from_str::<serde_json::Value>(&r).unwrap().is_array());
    let sum: serde_json::Value = serde_json::from_str(&proxy.get_traffic_summary(now - 3600, now + 1).await.unwrap()).unwrap();
    assert!(sum["rx_bytes"].is_u64() && sum["peak_rx_bps"].is_number());
    let daily: serde_json::Value = serde_json::from_str(&proxy.get_daily_usage(14).await.unwrap()).unwrap();
    assert!(daily.is_array());
    assert_eq!(proxy.version().await.unwrap(), env!("CARGO_PKG_VERSION"));

    // settings: valid, invalid
    proxy.set_setting("refresh_ms", "1500").await.unwrap();
    let s: serde_json::Value = serde_json::from_str(&proxy.get_settings().await.unwrap()).unwrap();
    assert_eq!(s["refresh_ms"], 1500);
    let err = proxy.set_setting("refresh_ms", "1").await.unwrap_err();
    assert!(err.to_string().contains("out of range"), "{err}");
    assert!(proxy.set_setting("bogus", "1").await.is_err());

    tx.send(()).unwrap();
    task.await.unwrap().unwrap();
}

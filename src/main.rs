use anyhow::Context;
use resmon::db::{default_db_path, Store};
use resmon::monitoring::{service::Service, Paths};
use resmon::network::format::{format_rate, format_size};
use resmon::{dbus, BUS_NAME};
use std::time::Duration;

fn open_store() -> Store {
    let path = std::env::var_os("RESMON_DB").map(Into::into).unwrap_or_else(default_db_path);
    match Store::open(&path) {
        Ok(s) => {
            tracing::info!("database: {}", path.display());
            s
        }
        Err(e) => {
            tracing::error!("cannot open database {}: {e}; history will not be persisted", path.display());
            Store::open_memory().expect("in-memory sqlite")
        }
    }
}

/// `resmond --once`: sample for one second and print the result (debug aid).
async fn once() -> anyhow::Result<()> {
    let svc = Service::new(Store::open_memory()?, Paths::default());
    svc.tick();
    tokio::time::sleep(Duration::from_secs(1)).await;
    let s = svc.tick();
    let n = &s.network;
    println!("interface : {}", n.iface.as_deref().unwrap_or("-"));
    println!("down / up : {} / {}", format_rate(n.rx_bps), format_rate(n.tx_bps));
    println!("totals    : {} / {}", format_size(n.total_rx), format_size(n.total_tx));
    println!("{}", serde_json::to_string_pretty(&s)?);
    Ok(())
}

#[tokio::main]
async fn main() -> anyhow::Result<()> {
    tracing_subscriber::fmt()
        .with_env_filter_compat()
        .init();
    match std::env::args().nth(1).as_deref() {
        Some("--once") => return once().await,
        Some("--init-db") => {
            let path = std::env::var_os("RESMON_DB").map(Into::into).unwrap_or_else(default_db_path);
            let store = Store::open(&path).with_context(|| format!("cannot initialise {}", path.display()))?;
            println!("{} (schema v{})", path.display(), store.schema_version()?);
            return Ok(());
        }
        Some("--help") | Some("-h") => {
            println!("resmond [--once | --init-db]\n\nSession D-Bus service {BUS_NAME}.\n  --once     sample for one second, print, exit\n  --init-db  create/migrate the SQLite database, exit\nEnv: RESMON_DB (database path), RUST_LOG (error|warn|info|debug).");
            return Ok(());
        }
        _ => {}
    }

    let svc = Service::new(open_store(), Paths::default());
    let conn = dbus::serve(BUS_NAME, svc.clone()).await.context("cannot claim the D-Bus name (already running?)")?;
    tracing::info!("serving {BUS_NAME}");

    let shutdown = async {
        use tokio::signal::unix::{signal, SignalKind};
        let mut term = signal(SignalKind::terminate()).expect("SIGTERM handler");
        tokio::select! {
            _ = term.recv() => {}
            _ = tokio::signal::ctrl_c() => {}
        }
        tracing::info!("shutting down");
    };
    dbus::run(&conn, svc, shutdown).await
}

trait EnvFilterCompat {
    fn with_env_filter_compat(self) -> Self;
}
impl EnvFilterCompat for tracing_subscriber::fmt::SubscriberBuilder {
    /// Honour `RUST_LOG=debug|info|warn` without pulling in the env-filter feature.
    fn with_env_filter_compat(self) -> Self {
        let level = match std::env::var("RUST_LOG").ok().as_deref() {
            Some("trace") => tracing::Level::TRACE,
            Some("debug") => tracing::Level::DEBUG,
            Some("warn") => tracing::Level::WARN,
            Some("error") => tracing::Level::ERROR,
            _ => tracing::Level::INFO,
        };
        self.with_max_level(level)
    }
}

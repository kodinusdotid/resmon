# Architecture

```
┌─────────────── GNOME Shell (GJS) ───────────────┐        ┌────────────── resmond (Rust) ──────────────┐
│ extension.js  panel indicator + popup (St)      │        │ dbus/        zbus interface + sampling loop │
│ lib/graph.js  St.DrawingArea / Cairo            │ D-Bus  │ monitoring/  Engine, Service, history       │
│ lib/client.js Gio.DBusProxy, name watch, retry  │◀──────▶│ network/     iface discovery, rate calc     │
│ lib/format.js pure formatting helpers           │ session│ resources/   cpu, memory, disk, system      │
└─────────────────────────────────────────────────┘  bus   │ db/          SQLite store, migrations       │
                                                            │ config/      validated settings             │
                                                            └───────────────────┬─────────────────────────┘
                                                                                │ /proc, /sys, statvfs
                                                            ~/.local/share/resmon/resmon.db (SQLite, WAL)
```

## Responsibilities

| Module | Responsibility |
|---|---|
| `network::rate` | `RateCalc`: delta of byte counters ÷ elapsed monotonic time. Returns nothing for the first sample, after an interface change, on a counter decrease (reset/wrap) or zero elapsed time – the new reading becomes the baseline. |
| `network::iface` | Reads `/sys/class/net`, parses `/proc/net/route`, picks the automatic interface, reads counters, IPv4 via `getifaddrs`. |
| `network::format` | `12.40 MB/s` style units (1024-based, same convention as the reference). |
| `resources::*` | Pure parsers (`&str` in, structs out) for `/proc/stat`, `meminfo`, `diskstats`, `uptime`, `loadavg`, `os-release`; `statvfs` for disk usage. `DiskIoCalc`/`CpuCalc` do delta maths. |
| `monitoring::Engine` | One `tick()` = one sample of everything → `Snapshot`. Accumulates fixed-width history buckets and lifetime totals. Does **no** I/O besides reading proc/sys, and takes its `/proc` & `/sys` roots as parameters, so tests drive it with a fake tree. |
| `monitoring::service::Service` | Owns `Engine` + `Store`; implements every operation (snapshot, history, settings, flush, prune). Transport-agnostic. |
| `monitoring::history` | Time-weighted down-sampling of buckets into ≤ N graph points. |
| `db` | SQLite access, migrations (`PRAGMA user_version`), batched writes, retention, corruption recovery. |
| `config` | `Settings` with per-key range validation; stored as rows in `settings`. |
| `dbus` | `org.resmon.Monitor1` object, `serve()` (claim name) and `run()` (sampling loop, signal emission, scheduled flush/prune, graceful shutdown). |

GJS does presentation only: it never reads `/proc`, never touches SQLite.

## Data flow

1. `dbus::run` loops: `Service::tick()` → `Engine::tick()` reads counters/proc files → `Snapshot`.
2. The snapshot is serialised to JSON and emitted as signal `Updated`. Nothing is polled by the extension.
3. Engine adds each network delta to the current *bucket* (default 5 s). Closed buckets wait in memory.
4. Every `flush_interval_secs` (30 s) one `spawn_blocking` transaction writes buckets + totals. Failure re-queues the batch (bounded to 20 000 buckets).
5. Hourly: rows older than `retention_days` are deleted. On shutdown (SIGTERM/Ctrl-C) partial buckets are flushed.
6. `GetNetworkHistory(window, max_points)` merges DB rows with not-yet-flushed buckets (store lock → engine lock, always in that order) and averages them into ≤ `max_points` slots, time-weighted.
7. The graph is seeded from that call when the popup opens (or the window/connection changes) and extended with live samples from `Updated`; samples closer than one slot are averaged so memory stays bounded.

Performance: reading ~6 small files per tick; the extension only updates popup widgets and repaints the graph while the popup is open (the panel label updates always). Measured idle daemon: ≈ 7 MB RSS, 9 threads, < 0.1 % CPU at 1 s interval.

## D-Bus interface

Bus: **session**. Name `org.resmon.Monitor`, path `/org/resmon/Monitor`, interface `org.resmon.Monitor1`.
All structured payloads are JSON strings (one `JSON.parse` in GJS; schema stays flexible).

| Member | Signature | Description |
|---|---|---|
| `GetSnapshot()` | `→ s` | Latest sample (`{}` before the first). |
| `GetNetworkHistory(window_secs u, max_points u)` | `→ s` | `[{t, rx_bps, tx_bps}]`, `t` = slot start (unix s). Window clamped 10 s … 31 d, points 1 … 2000. |
| `GetNetworkHistoryRange(start x, end x, max_points u)` | `→ s` | Same points for an absolute span (unix s) – browse earlier periods. |
| `GetTrafficSummary(start x, end x)` | `→ s` | `{rx_bytes, tx_bytes, covered_secs, peak_rx_bps, peak_tx_bps, avg_rx_bps, avg_tx_bps}` (peaks are bucket averages). |
| `GetDailyUsage(days u)` | `→ s` | `[{day:"YYYY-MM-DD", rx_bytes, tx_bytes}]`, local days, oldest first, 1–400 days. |
| `GetResourceHistory(window_secs u, max_points u)` | `→ s` | `[{t, cpu_pct, mem_pct, swap_pct, disk_read_bps, disk_write_bps}]` |
| `GetInterfaces()` | `→ s` | `[{name, kind, state, mac, mtu, speed_mbps}]`, loopback excluded. |
| `GetSettings()` | `→ s` | Current settings object. |
| `SetSetting(key s, value s)` | `→ ()` | Validates, persists, applies. Errors: `org.freedesktop.DBus.Error.InvalidArgs`. |
| `Updated(snapshot s)` | signal | Every sampling tick. |
| `SettingsChanged(settings s)` | signal | After a successful `SetSetting`. |
| `Version` | property `s` | Daemon version. |
| `Persistent` | property `b` | `false` when history is memory-only (database unusable). |

Snapshot shape:

```jsonc
{ "ts": 1797514976, "interval_ms": 1000,
  "network": { "available": true, "error": null, "iface": "wlp0s20f3", "auto": true,
               "info": {"name","kind","state","mac","mtu","speed_mbps"}, "ip": "192.168.1.50",
               "rx_bps": 16483.9, "tx_bps": 87491.2, "session_rx": 0, "session_tx": 0,
               "total_rx": 0, "total_tx": 0 },
  "resources": { "cpu_pct": 27.0|null, "cores": 8, "load": [0.5,0.4,0.3]|null,
                 "memory": {"mem_total","mem_used","mem_pct","swap_total","swap_used","swap_pct"}|null,
                 "disk": {"mount","total","used","available","pct"}|null,
                 "disk_read_bps": 0.0|null, "disk_write_bps": 0.0|null, "uptime_secs": 123.4|null },
  "system": { "hostname","os","kernel","cpu_model","cores" } }
```
Unavailable data is `null`/`available:false`; the UI renders "—".

Settings keys: `refresh_ms` (500–10000), `interface` (`auto` | name), `history_window_secs` (60–86400),
`retention_days` (1–365, default 14), `persist_interval_secs` (1–300), `flush_interval_secs` (5–600),
`disk_mount` (absolute path), `record_resources` (true/false).

## Reliability

| Concern | Behaviour |
|---|---|
| Daemon not running | The extension watches the bus name with `AUTO_START` (D-Bus activation via `org.resmon.Monitor.service`), shows "—" and, while offline, calls `StartServiceByName` with 2/5/10/30 s back-off. |
| Daemon restarts / crashes | Name watcher fires `vanished`/`appeared`; proxy is rebuilt, snapshot/settings/history refetched. Tested in `tests/js/client.test.js`. |
| Bus connection lost in the daemon | 5 consecutive failed signal emissions → `run()` returns an error → process exits non-zero, activation/systemd restarts it. |
| GNOME Shell restart | Extension is re-enabled → new client; the daemon is unaffected and history is intact. |
| Interface missing / unreadable | `available:false`, an `error` string (incl. permission denied), rate baseline reset, rescan on next tick; switching back never yields a bogus spike. |
| Database cannot be opened | Falls back to an in-memory store (`Persistent=false`), logged. |
| Corrupt database | File renamed `*.corrupt-<ts>`, fresh DB created. |
| Write failure | Batch re-queued and retried at the next flush. |
| Extension disabled | `destroy()` stops the client (cancels pending calls, unwatches the name, removes retry sources), disconnects signals and destroys widgets. |
| Main-thread blocking | All D-Bus calls are async (promisified `Gio`); no file or database access in GJS. |

## Decisions

* **Rust daemon + D-Bus**, not a Rust shell extension: shell extensions must be GJS.
* **Own `/proc`+`/sys` parsing** instead of `sysinfo`: fewer dependencies, tiny footprint, testable pure parsers, exactly the counters needed.
* **Signals instead of polling**: one sampling loop in one process regardless of how many clients.
* **JSON payloads**: trivially consumable from GJS; type-safety lives in Rust serde structs.
* **Bucketed history** (5 s default) instead of per-second rows: 17 k rows/day instead of 86 k, graph resolution is unaffected for windows ≥ 1 min.
* **`rusqlite` with bundled SQLite**: no system `libsqlite3-dev` needed, consistent version.
* **D-Bus activation file, systemd unit optional**: works on any session; the extension also re-triggers activation itself.
* **Automatic interface = default route** (not an aggregate of all adapters as in the reference): avoids double counting VPN/virtual interfaces; users can still pick any interface.

## Known limitations and future work

* The extension UI has been **syntax-checked and its logic/D-Bus client tested under `gjs`, but not rendered inside a live GNOME Shell 51 session** in this environment (no private session bus available to run a nested shell). Layout/CSS may need minor tweaks on first run.
* Newly installed extensions are only discovered by GNOME Shell on Wayland after re-login.
* Totals are per interface and persisted from the moment the daemon first ran; there is no UI to reset them yet (delete rows from `net_totals`).
* Disk I/O sums whole physical block devices; device-mapper/LVM/loop devices are excluded to avoid double counting.
* No per-process traffic, GPU or temperature monitoring (out of scope).
* Panel width is fixed to avoid jitter; very large rates (≥ 1000 GB/s) may be clipped.
* Possible improvements: prefs window (panel format, colours), per-interface graph filter, resource-history graph in the popup (the `GetResourceHistory` D-Bus method already exists), reset-totals action, optional aggregation of all interfaces.

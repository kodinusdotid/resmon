# Development

## Layout

```
src/            Rust crate `resmon` (lib) + binary `resmond`
  config/ db/ dbus/ monitoring/ network/ resources/
tests/          Rust integration tests (engine, db, dbus) and tests/js (gjs)
extension/resmon@projects.kodinus.id/   GNOME Shell extension (extension.js, lib/, stylesheet.css, metadata.json)
data/           D-Bus activation template, optional systemd unit
scripts/        install, uninstall, verify-install, test-extension
docs/           reference implementation (base-macdock.wh.cpp)
```

## Build & test

```bash
cargo build                         # debug daemon
cargo test                          # 26 unit + 6 db + 5 engine + 1 D-Bus integration tests
cargo clippy --all-targets          # clean
./scripts/test-extension.sh         # metadata vs. installed shell, JS syntax, format.js unit tests,
                                    # client.js ↔ real resmond (connect, signals, settings, kill/restart)
./scripts/verify-install.sh         # install → run → query → uninstall in a temp prefix
```

What the tests cover

| Area | Where |
|---|---|
| Rate maths: deltas, elapsed time, counter reset, interface switch | `network/rate.rs` tests |
| Interface discovery, default route, auto selection, fake sysfs | `network/iface.rs` tests |
| Parsers for CPU/mem/disk/uptime | `resources/*` tests |
| Whole engine on a fake `/proc` + `/sys`: reset, vanish/return, manual/missing interface, buckets → DB, totals across restart | `tests/engine.rs` |
| Migrations, settings, batching, retention, corruption, unwritable path | `tests/db.rs` |
| D-Bus: signal delivery, all methods, settings validation (uses the session bus, unique test name; skipped without a bus) | `tests/dbus.rs` |
| GJS client: reconnect, offline calls, settings | `tests/js/client.test.js` |

## Running during development

```bash
RUST_LOG=debug RESMON_DB=/tmp/dev.db cargo run --bin resmond     # daemon in the foreground
cargo run -q -- --once                                           # single sample, human + JSON output
busctl --user monitor org.resmon.Monitor                         # watch signals
busctl --user call org.resmon.Monitor /org/resmon/Monitor org.resmon.Monitor1 SetSetting ss refresh_ms 500
```

Extension: symlink for live editing, then restart the shell (log out/in on Wayland):

```bash
ln -s "$PWD/extension/resmon@projects.kodinus.id" ~/.local/share/gnome-shell/extensions/resmon@projects.kodinus.id
journalctl --user -f -g 'resmon|gnome-shell'
```
Look at it with *Looking Glass* (<kbd>Alt</kbd>+<kbd>F2</kbd> → `lg`) → Extensions. A nested shell
(`dbus-run-session -- gnome-shell --devkit`) needs `mutter-devkit` and `dbus-run-session`, which were not available on the development machine.

## UI design rules (extension/…/stylesheet.css)

* Spacing scale **4 / 8 / 12 px** only. Layout lives in CSS classes (`resmon-root`, `resmon-page`, `resmon-card`, `resmon-rows`, `resmon-hgap`, `resmon-chips`, `resmon-bar-row`); no inline `style:` strings in JS.
* One padded root (`resmon-root`) holds the tabs and pages, so every card shares the same left/right edges. Native menu rows are not used inside the popup.
* Radius: 12 cards · 8 inner surfaces (graph, option rows) · 99 pills (tabs, chips). Download is always blue `#78aeed`, upload orange `#ffa348`.
* New controls: reuse `Chips` (pill choices), `.resmon-option` (list choice), `SegBar` (usage bars), `_kv()` (label/value rows).

## Conventions

* Parsers are pure functions on `&str`; I/O lives at the edges (`Engine`) and takes root paths so tests use a temp tree.
* GJS: the only file access is `lib/local-backend.js` (small `/proc` and `/sys` reads and one JSON state file in the user data dir); no database, no subprocesses, no other blocking calls. Every source/signal id is stored and removed in `destroy()`.
* `lib/backend.js` runs the built-in sampler by default and switches to the optional `resmond` daemon while it is on the bus. Both must return the same snapshot shape; change one, change the other.
* Schema changes = new migration appended. Setting changes = add the key to `config::Settings::set` and `KEYS` with a range.
* Add a D-Bus member: edit `src/dbus/mod.rs`, extend `tests/dbus.rs`, document in ARCHITECTURE.md.

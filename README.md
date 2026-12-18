# NetSpeed & Resource Monitor

Real-time network speed, traffic history and system resources in the GNOME Shell top bar.

```
 top bar:   ↓ 12.40 MB/s   ↑ 1.82 MB/s
 popup:     Network   – speeds, 1 min … 24 h traffic graph, interface, IP, link speed, session/total data
            Resources – CPU, memory, swap, disk usage, disk read/write, uptime, load, system info
```

A **GNOME Shell extension** (GJS) that works on its own with a built-in sampler, plus an optional
**Rust daemon** (`resmond`) that adds long-term history (SQLite) over the session D-Bus. The
extension uses the daemon whenever it is running and falls back to the built-in sampler otherwise.

| Part | Tech | Directory |
|---|---|---|
| Monitoring engine, SQLite persistence, D-Bus service | Rust, Tokio, zbus, rusqlite | `src/` |
| Top-bar indicator, popup, graph | GJS, St, Cairo | `extension/resmon@projects.kodinus.id/` |
| Install / test scripts, D-Bus + systemd files | bash | `scripts/`, `data/` |

Author / website: [Kodinus](https://www.kodinus.co.id)

Target: Ubuntu 26.10 / **GNOME Shell 51** (detected and tested on the development machine).

| Ubuntu | GNOME Shell | Support |
|---|---|---|
| 26.10 | 51 | tested |
| 25.10, 25.04, 24.10, 24.04 | 49, 48, 47, 46 | declared in `metadata.json`, **untested** |
| 22.04, 20.04, 18.04 | 42, 3.36, 3.28 | not supported by the extension (legacy `imports` format needs a separate frontend); the Rust daemon itself is portable |
The reference `docs/base-macdock.wh.cpp` (a Windows taskbar mod) was used for its
counter-delta rate maths, reset handling, adapter re-scan cadence, unit formatting and batched
history flushing; none of its Windows/MacDock UI code is used.

## Quick start

```bash
./scripts/install.sh          # builds, installs to ~/.local, enables the extension
# Wayland: log out and in once, then:  gnome-extensions enable resmon@projects.kodinus.id
```

Details: [INSTALLATION.md](INSTALLATION.md). Uninstall: `./scripts/uninstall.sh [--purge]`.

## Features

* RX/TX speed from `/sys/class/net/<if>/statistics`, computed from counter deltas and real elapsed time;
  counter resets, vanished and switched interfaces never produce spikes.
* Automatic interface selection (default route, else first physical link that is up) or manual choice; Ethernet, Wi-Fi and others.
* Automatic units B/s → GB/s; session and lifetime (persisted) totals; interface kind, IP, MAC, MTU, link speed.
* **Live**, **History** and **Settings** tabs (interface, refresh interval, detailed-history retention): browse earlier periods (1 h – 7 d, back/forward), period summary (downloaded, uploaded, peak, average, data coverage) and the last 14 days of daily usage, all from SQLite.
* Graph with separate download (filled blue) and upload (orange line) series, auto "nice" scale, windows 1 min – 24 h, live updates, history survives restarts.
* CPU, RAM, swap, disk usage (configurable mount), disk read/write throughput (physical devices only), uptime, load, host/OS/kernel/CPU model.
* Configurable refresh (0.5–10 s), retention (1–365 days), flush interval, persist bucket width.
* Backend failures are survivable: the extension works on its own with a built-in sampler (`/proc`, in-memory history) and switches to `resmond` when it is running, back again when it stops; the daemon falls back to in-memory history if the database cannot be opened and quarantines a corrupt database.

## Documentation

* [ARCHITECTURE.md](ARCHITECTURE.md) – components, data flow, D-Bus interface, design decisions
* [DATABASE.md](DATABASE.md) – schema, migrations, retention, write strategy
* [INSTALLATION.md](INSTALLATION.md) – build, install, uninstall, troubleshooting
* [DEVELOPMENT.md](DEVELOPMENT.md) – layout, tests, debugging

## Known limitations

See the end of [ARCHITECTURE.md](ARCHITECTURE.md#known-limitations-and-future-work).

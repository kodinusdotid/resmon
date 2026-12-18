# Installation

## Requirements

* Ubuntu 26.10 (or any Linux with) GNOME Shell **51** — `gnome-shell --version`
* Rust ≥ 1.85 with Cargo (`rustup`), a C compiler (`sudo apt install build-essential`) – SQLite is compiled in
* A session D-Bus (always present in a GNOME session)

## Install

```bash
git clone <this repo> && cd resmon
./scripts/install.sh
```

The script:

1. `cargo build --release --bin resmond`
2. installs `~/.local/bin/resmond`
3. writes `~/.local/share/dbus-1/services/org.resmon.Monitor.service` (D-Bus activation: the daemon starts on demand)
4. creates/migrates the database (`resmond --init-db`) in `~/.local/share/resmon/`
5. copies the extension to `~/.local/share/gnome-shell/extensions/resmon@projects.kodinus.id`
6. tries `gnome-extensions enable resmon@projects.kodinus.id`

GNOME Shell only discovers new extensions at start-up: on **Wayland log out and back in**, then run
`gnome-extensions enable resmon@projects.kodinus.id` (on X11: <kbd>Alt</kbd>+<kbd>F2</kbd>, `r`).

Environment overrides: `PREFIX`, `BIN_DIR`, `DBUS_DIR`, `EXT_ROOT`, `NO_ENABLE=1`, `NO_BUILD=1`.

Optional systemd user service (restart policy, sandboxing) instead of bare D-Bus activation:

```bash
mkdir -p ~/.config/systemd/user && cp data/resmond.service ~/.config/systemd/user/
systemctl --user daemon-reload && systemctl --user enable --now resmond
```

## Verify

```bash
./scripts/verify-install.sh          # installs into a temp prefix, starts the daemon, queries it, uninstalls
busctl --user call org.resmon.Monitor /org/resmon/Monitor org.resmon.Monitor1 GetSnapshot
~/.local/bin/resmond --once          # one-second sample printed to the terminal
gnome-extensions info resmon@projects.kodinus.id
```

## Uninstall

```bash
./scripts/uninstall.sh          # keeps ~/.local/share/resmon (history)
./scripts/uninstall.sh --purge  # also deletes the database
```

## Troubleshooting

| Symptom | Check |
|---|---|
| No indicator after install | Log out/in (Wayland). `gnome-extensions list` must show the UUID; `gnome-extensions enable …`. |
| Extension state `OUT OF DATE` | `metadata.json` `shell-version` must contain your major version (`gnome-shell --version`). |
| Popup says "backend is not running" | `~/.local/bin/resmond` exists? `busctl --user list | grep resmon`. Run `resmond` in a terminal to see errors (`RUST_LOG=debug`). |
| `cannot claim the D-Bus name` | Another instance is running: `pkill -x resmond`. |
| Shows "—" for the network | No active interface (`ip route`), or pick one in the popup → *Interface*. Check `resmond --once`. |
| History empty after restart | `Persistent` property false? `busctl --user get-property org.resmon.Monitor /org/resmon/Monitor org.resmon.Monitor1 Persistent`; check permissions of `~/.local/share/resmon`. |
| Extension errors | `journalctl --user -b -g resmon` or `journalctl /usr/bin/gnome-shell -f`. |

## Debian/Ubuntu package

```bash
./scripts/build-deb.sh              # writes dist/resmon_<version>_<arch>.deb
sudo apt install ./dist/resmon_*.deb
```

The package installs `resmond` to `/usr/bin`, the extension to
`/usr/share/gnome-shell/extensions/`, the D-Bus activation file and an optional
systemd user unit. Log out and back in, then run
`gnome-extensions enable resmon@projects.kodinus.id`.

## Other packages

All formats install the same layout through `scripts/install-files.sh [DESTDIR] [PREFIX]`.

| Format | How |
|---|---|
| Tarball | `./scripts/build-tarball.sh`, then `sudo ./install.sh [PREFIX]` inside the extracted folder (default `/usr/local`) |
| Extension zip (extensions.gnome.org) | `./scripts/build-extension-zip.sh` |
| Arch | `cd packaging/arch && makepkg -si` (set `sha256sums` with `updpkgsums` once the tag exists) |
| Fedora/openSUSE | `packaging/rpm/resmon.spec`, built with `rpmbuild -bb` (see `.github/workflows/release.yml`) |

Pushing a `v*` tag runs `.github/workflows/release.yml`, which builds the `.deb`, `.rpm`, tarball
and extension zip and attaches them to a GitHub release.

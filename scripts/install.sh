#!/usr/bin/env bash
# Build and install resmond + the GNOME Shell extension for the current user.
#
# Options (environment):
#   PREFIX=~/.local          install prefix (binary goes to $PREFIX/bin)
#   BIN_DIR, DBUS_DIR, EXT_ROOT   override individual destinations
#   NO_ENABLE=1              do not try to enable the extension
#   NO_BUILD=1               reuse target/release/resmond
set -euo pipefail
cd "$(dirname "$0")/.."

UUID="resmon@projects.kodinus.id"
PREFIX="${PREFIX:-$HOME/.local}"
BIN_DIR="${BIN_DIR:-$PREFIX/bin}"
DBUS_DIR="${DBUS_DIR:-${XDG_DATA_HOME:-$HOME/.local/share}/dbus-1/services}"
EXT_ROOT="${EXT_ROOT:-${XDG_DATA_HOME:-$HOME/.local/share}/gnome-shell/extensions}"

command -v cargo >/dev/null || { echo "cargo not found: install Rust (https://rustup.rs)"; exit 1; }
command -v cc >/dev/null || { echo "a C compiler is required to build bundled SQLite (sudo apt install build-essential)"; exit 1; }

SHELL_MAJOR=$(gnome-shell --version 2>/dev/null | grep -oE '[0-9]+' | head -1 || true)
if [ -n "$SHELL_MAJOR" ] && [ "$SHELL_MAJOR" -lt 46 ]; then
  echo "GNOME Shell $SHELL_MAJOR detected. This extension targets GNOME Shell 46-51 (Ubuntu 24.04 and newer);"
  echo "older shells (Ubuntu 22.04 and earlier) need the legacy frontend, which is not available yet."
  echo "The backend would still work, but the indicator cannot be shown. Aborting."
  exit 1
fi

if [ -z "${NO_BUILD:-}" ]; then
  echo "==> building resmond (release)"
  cargo build --release --bin resmond
fi

echo "==> installing backend to $BIN_DIR"
# stop a running daemon so the binary can be replaced; D-Bus activation restarts it on demand
[ -n "${NO_KILL:-}" ] || pkill -x resmond 2>/dev/null || true
install -Dm755 target/release/resmond "$BIN_DIR/resmond"

echo "==> installing D-Bus activation file to $DBUS_DIR"
mkdir -p "$DBUS_DIR"
sed "s|@BINDIR@|$BIN_DIR|" data/org.resmon.Monitor.service.in > "$DBUS_DIR/org.resmon.Monitor.service"

echo "==> initialising database"
"$BIN_DIR/resmond" --init-db

echo "==> installing extension to $EXT_ROOT/$UUID"
rm -rf "${EXT_ROOT:?}/$UUID"
mkdir -p "$EXT_ROOT"
cp -r "extension/$UUID" "$EXT_ROOT/$UUID"

if [ -z "${NO_ENABLE:-}" ] && command -v gnome-extensions >/dev/null; then
  if gnome-extensions enable "$UUID" 2>/dev/null; then
    echo "==> extension enabled"
  else
    echo "==> extension installed, but the running shell has not discovered it yet."
  fi
fi

cat <<MSG

Done. If the indicator does not appear:
  * Wayland: log out and back in (GNOME Shell only scans for new extensions at start-up),
             then run:  gnome-extensions enable $UUID
  * X11:     Alt+F2, type 'r', Enter.
Debug:   journalctl --user -f -g resmon     |   $BIN_DIR/resmond --once
MSG

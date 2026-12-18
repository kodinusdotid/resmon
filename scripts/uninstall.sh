#!/usr/bin/env bash
# Remove everything install.sh installed. Pass --purge to also delete the database.
set -euo pipefail
UUID="resmon@projects.kodinus.id"
PREFIX="${PREFIX:-$HOME/.local}"
BIN_DIR="${BIN_DIR:-$PREFIX/bin}"
DBUS_DIR="${DBUS_DIR:-${XDG_DATA_HOME:-$HOME/.local/share}/dbus-1/services}"
EXT_ROOT="${EXT_ROOT:-${XDG_DATA_HOME:-$HOME/.local/share}/gnome-shell/extensions}"
DATA_DIR="${XDG_DATA_HOME:-$HOME/.local/share}/resmon"

command -v gnome-extensions >/dev/null && gnome-extensions disable "$UUID" 2>/dev/null || true
[ -n "${NO_KILL:-}" ] || pkill -x resmond 2>/dev/null || true
rm -f  "$BIN_DIR/resmond" "$DBUS_DIR/org.resmon.Monitor.service"
rm -rf "${EXT_ROOT:?}/$UUID"
rm -f  "$HOME/.config/systemd/user/resmond.service"
if [ "${1:-}" = "--purge" ]; then
  rm -rf "$DATA_DIR"
  echo "database removed ($DATA_DIR)"
else
  echo "kept history database in $DATA_DIR (use --purge to delete it)"
fi
echo "uninstalled"

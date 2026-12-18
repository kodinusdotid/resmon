#!/usr/bin/env bash
# Install the system-wide file layout (used by the deb, rpm, Arch, Nix and tarball packaging).
#
#   scripts/install-files.sh [DESTDIR] [PREFIX]
#
# Environment:
#   BINARY   path to the built resmond (default: <repo>/target/release/resmond)
set -euo pipefail
HERE="$(cd "$(dirname "$0")/.." && pwd)"
DESTDIR="${1:-}"
PREFIX="${2:-/usr}"
UUID="resmon@projects.kodinus.id"
BINARY="${BINARY:-$HERE/target/release/resmond}"
D="$DESTDIR$PREFIX"

[ -x "$BINARY" ] || { echo "resmond binary not found at $BINARY (run cargo build --release first)" >&2; exit 1; }

install -Dm755 "$BINARY" "$D/bin/resmond"

install -d "$D/share/gnome-shell/extensions"
rm -rf "${D:?}/share/gnome-shell/extensions/$UUID"
cp -r "$HERE/extension/$UUID" "$D/share/gnome-shell/extensions/$UUID"
find "$D/share/gnome-shell/extensions/$UUID" -type d -exec chmod 755 {} +
find "$D/share/gnome-shell/extensions/$UUID" -type f -exec chmod 644 {} +

install -d "$D/share/dbus-1/services"
sed "s|@BINDIR@|$PREFIX/bin|" "$HERE/data/org.resmon.Monitor.service.in" \
  > "$D/share/dbus-1/services/org.resmon.Monitor.service"
chmod 644 "$D/share/dbus-1/services/org.resmon.Monitor.service"

install -d "$D/lib/systemd/user"
sed "s|%h/.local/bin/resmond|$PREFIX/bin/resmond|" "$HERE/data/resmond.service" \
  > "$D/lib/systemd/user/resmond.service"
chmod 644 "$D/lib/systemd/user/resmond.service"

install -Dm644 "$HERE/README.md" "$D/share/doc/resmon/README.md"
install -Dm644 "$HERE/LICENSE" "$D/share/licenses/resmon/LICENSE"

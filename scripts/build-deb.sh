#!/usr/bin/env bash
# Build a .deb containing resmond, the GNOME Shell extension, the D-Bus
# activation file and the optional systemd user unit.
#
# Options (environment):
#   NO_BUILD=1    reuse target/release/resmond
#   OUT_DIR=dist  where the .deb is written
set -euo pipefail
cd "$(dirname "$0")/.."

UUID="resmon@projects.kodinus.id"
OUT_DIR="${OUT_DIR:-dist}"
VERSION=$(sed -n 's/^version *= *"\(.*\)"/\1/p' Cargo.toml | head -1)
ARCH=$(dpkg --print-architecture)
PKG="resmon_${VERSION}_${ARCH}"
ROOT="$(mktemp -d)/$PKG"
trap 'rm -rf "$(dirname "$ROOT")"' EXIT

command -v dpkg-deb >/dev/null || { echo "dpkg-deb not found (sudo apt install dpkg-dev)"; exit 1; }

if [ -z "${NO_BUILD:-}" ]; then
  echo "==> building resmond (release)"
  cargo build --release --locked --bin resmond
fi

echo "==> staging $PKG"
scripts/install-files.sh "$ROOT" /usr
# Debian wants the licence under share/doc/<pkg>/copyright
install -Dm644 LICENSE "$ROOT/usr/share/doc/resmon/copyright"
rm -rf "$ROOT/usr/share/licenses"

find "$ROOT" -type d -exec chmod 755 {} +

INSTALLED_KB=$(du -sk "$ROOT" | cut -f1)
install -d "$ROOT/DEBIAN"
cat > "$ROOT/DEBIAN/control" <<CTRL
Package: resmon
Version: $VERSION
Section: utils
Priority: optional
Architecture: $ARCH
Depends: gnome-shell (>= 46), libc6
Installed-Size: $INSTALLED_KB
Maintainer: Kodinus <https://www.kodinus.co.id>
Homepage: https://github.com/kodinusdotid/resmon
Description: NetSpeed & Resource Monitor for GNOME Shell
 Real-time network speed, traffic history and system resource monitor
 (CPU, memory, disk) as a GNOME Shell indicator.
 .
 Ships the GNOME Shell extension plus the optional resmond daemon, a
 per-user D-Bus session service (activated on demand) that keeps
 long-term history in SQLite.
CTRL

cat > "$ROOT/DEBIAN/postinst" <<'SH'
#!/bin/sh
set -e
if [ "$1" = configure ]; then
  echo "resmon: log out and back in, then run:"
  echo "  gnome-extensions enable resmon@projects.kodinus.id"
fi
exit 0
SH
cat > "$ROOT/DEBIAN/prerm" <<'SH'
#!/bin/sh
set -e
case "$1" in remove|upgrade) pkill -x resmond 2>/dev/null || true ;; esac
exit 0
SH
chmod 755 "$ROOT/DEBIAN/postinst" "$ROOT/DEBIAN/prerm"

mkdir -p "$OUT_DIR"
dpkg-deb --root-owner-group --build "$ROOT" "$OUT_DIR/$PKG.deb" >/dev/null
echo "==> $OUT_DIR/$PKG.deb"

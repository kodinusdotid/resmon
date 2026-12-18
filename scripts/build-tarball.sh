#!/usr/bin/env bash
# Build a generic prebuilt tarball: resmon-<version>-linux-<arch>.tar.gz
# Install with:  tar xf ... && cd resmon-*/ && sudo ./install.sh   (PREFIX=/usr/local by default)
#
# Options: NO_BUILD=1, OUT_DIR=dist
set -euo pipefail
cd "$(dirname "$0")/.."

OUT_DIR="${OUT_DIR:-dist}"
VERSION=$(sed -n 's/^version *= *"\(.*\)"/\1/p' Cargo.toml | head -1)
ARCH=$(uname -m)
NAME="resmon-${VERSION}-linux-${ARCH}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
S="$T/$NAME"

[ -n "${NO_BUILD:-}" ] || cargo build --release --locked --bin resmond

mkdir -p "$S/scripts"
cp target/release/resmond "$S/resmond"
cp -r extension data "$S/"
cp scripts/install-files.sh "$S/scripts/"
cp LICENSE README.md INSTALLATION.md "$S/"
cat > "$S/install.sh" <<'SH'
#!/usr/bin/env bash
# Usage: sudo ./install.sh [PREFIX]   (default /usr/local)
set -euo pipefail
cd "$(dirname "$0")"
BINARY="$PWD/resmond" exec ./scripts/install-files.sh "${DESTDIR:-}" "${1:-/usr/local}"
SH
chmod 755 "$S/install.sh" "$S/resmond"

mkdir -p "$OUT_DIR"
tar -C "$T" --owner=0 --group=0 -czf "$OUT_DIR/$NAME.tar.gz" "$NAME"
echo "==> $OUT_DIR/$NAME.tar.gz"

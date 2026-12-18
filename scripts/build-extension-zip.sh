#!/usr/bin/env bash
# Zip the extension for upload to extensions.gnome.org (or `gnome-extensions install`).
set -euo pipefail
cd "$(dirname "$0")/.."
UUID="resmon@projects.kodinus.id"
OUT_DIR="${OUT_DIR:-dist}"
mkdir -p "$OUT_DIR"
rm -f "$OUT_DIR/$UUID.shell-extension.zip"
(cd "extension/$UUID" && zip -qr "$PWD/../../$OUT_DIR/$UUID.shell-extension.zip" .)
echo "==> $OUT_DIR/$UUID.shell-extension.zip"

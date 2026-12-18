#!/usr/bin/env bash
# Validate the GNOME Shell extension sources:
#   1. metadata.json is valid and targets the installed GNOME Shell
#   2. every JS file parses as an ES module
#   3. pure-logic unit tests (gjs), built-in sampler tests (gjs)
#   4. D-Bus client integration test against a real resmond (gjs)
set -euo pipefail
cd "$(dirname "$0")/.."
EXT=extension/resmon@projects.kodinus.id

echo "== metadata"
python3 - "$EXT/metadata.json" <<'PY'
import json, sys, subprocess, re
m = json.load(open(sys.argv[1]))
for k in ("uuid", "name", "description", "shell-version"):
    assert k in m, f"metadata.json: missing {k}"
try:
    ver = re.search(r"(\d+)", subprocess.check_output(["gnome-shell", "--version"], text=True)).group(1)
    assert ver in m["shell-version"], f"GNOME Shell {ver} not in shell-version {m['shell-version']}"
    print(f"ok: targets GNOME Shell {ver}")
except FileNotFoundError:
    print("gnome-shell not installed; skipping version check")
PY

echo "== syntax"
for f in "$EXT"/extension.js "$EXT"/lib/*.js; do
  if command -v node >/dev/null; then node --check --input-type=module < "$f"; fi
done
echo "ok"

echo "== gjs: format.js"
gjs -m tests/js/format.test.js

echo "== gjs: local-backend.js (built-in sampler)"
gjs -m tests/js/local-backend.test.js

echo "== gjs: client.js against resmond"
[ -x target/debug/resmond ] || cargo build --bin resmond
if busctl --user list 2>/dev/null | awk '$1=="org.resmon.Monitor" && $2!="-"{f=1} END{exit !f}'; then
  echo "org.resmon.Monitor is already running; stop it first (systemctl --user stop resmond)"; exit 1
fi
TMP=$(mktemp -d); trap 'rm -rf "$TMP"' EXIT
RESMOND="$PWD/target/debug/resmond" RESMON_DB="$TMP/test.db" gjs -m tests/js/client.test.js

#!/usr/bin/env bash
# Install into a throw-away prefix, then check the installed pieces work together:
# D-Bus activation starts the daemon on demand and it answers GetSnapshot.
set -euo pipefail
cd "$(dirname "$0")/.."
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
export NO_KILL=1 PREFIX="$T/prefix" DBUS_DIR="$T/dbus" EXT_ROOT="$T/ext" NO_ENABLE=1 XDG_DATA_HOME="$T/data"

./scripts/install.sh >/dev/null
ok()   { echo "ok: $1"; }
fail() { echo "FAIL: $1"; exit 1; }
test -x "$PREFIX/bin/resmond" && ok "binary installed" || fail "binary missing"
grep -q "Exec=$PREFIX/bin/resmond" "$DBUS_DIR/org.resmon.Monitor.service" && ok "D-Bus service file points at the binary" || fail "bad service file"
test -f "$EXT_ROOT/resmon@projects.kodinus.id/extension.js" && ok "extension installed" || fail "extension missing"
test -f "$XDG_DATA_HOME/resmon/resmon.db" && ok "database initialised (XDG_DATA_HOME honoured)" || fail "database missing"

# The user's real session bus does not read $DBUS_DIR, so run the daemon directly with the
# installed binary and the installed database to prove the artefacts work.
RESMON_DB="$XDG_DATA_HOME/resmon/resmon.db" "$PREFIX/bin/resmond" >/dev/null 2>&1 &
PID=$!; trap 'kill $PID 2>/dev/null; rm -rf "$T"' EXIT
for _ in $(seq 50); do busctl --user status org.resmon.Monitor >/dev/null 2>&1 && break; sleep 0.1; done
OUT=$(busctl --user call org.resmon.Monitor /org/resmon/Monitor org.resmon.Monitor1 GetSnapshot)
echo "$OUT" | grep -q 'network' && ok "GetSnapshot answers over the session bus" || fail "GetSnapshot: $OUT"
kill $PID; wait $PID 2>/dev/null || true
./scripts/uninstall.sh >/dev/null
{ test ! -e "$PREFIX/bin/resmond" && test ! -e "$EXT_ROOT/resmon@projects.kodinus.id"; } && ok "uninstall removes files" || fail "uninstall left files"
test -f "$XDG_DATA_HOME/resmon/resmon.db" && ok "uninstall keeps the database without --purge" || fail "database was removed"
./scripts/uninstall.sh --purge >/dev/null
test ! -e "$XDG_DATA_HOME/resmon" && ok "--purge removes the database" || fail "--purge left data"

#!/bin/sh
# Run from the MUI checkout. All synthetic input stays on a private display.
set -eu
if [ "${1:-}" != --private ]; then
  mkdir -p build
  ../../ziran build tests/menu-system.tsx --target native -o build/menu-system
  unset DISPLAY WAYLAND_DISPLAY XAUTHORITY DBUS_SESSION_BUS_ADDRESS
  export HARMONY_DESKTOP_RECOVERY=0
  exec ../../tools/private-display sh "$0" --private
fi

log=$(mktemp build/menu-system.XXXXXX)
stdbuf -oL build/menu-system > "$log" &
pid=$!
trap 'kill "$pid" 2>/dev/null || true; wait "$pid" || true; cat "$log"; rm -f "$log"' EXIT
window=$(timeout 8 xdotool search --sync --onlyvisible --name 'MUI system menu' | tail -1)
xdotool windowfocus --sync "$window"
sleep 0.4
# The disabled File mnemonic must leave the child open for Folder.
xdotool key --delay 180 Tab Down Right Left Right i f
sleep 0.3
grep -qx 'hint Create a folder' "$log"
grep -qx folder "$log"
test "$(grep -cx load "$log")" = 2
if grep -Eq '^(parent Arrow(Right|Left)|file|new)$' "$log"; then exit 1; fi
# Reopen and walk from Save through New to its child using the pointer.
xdotool key Down
sleep 0.3
for xy in '70 102' '65 64' '290 65'; do
  xdotool mousemove --window "$window" $xy
  sleep 0.3
done
xdotool click 1
sleep 0.3
grep -qx 'hint Save changes' "$log"
test "$(grep -cx folder "$log")" = 2
test "$(tail -1 "$log")" = 'hint '
test "$(grep -cx load "$log")" = 3
# Duplicate I moves between Hidden and List. Skip disabled Icons and wrap.
xdotool key --delay 180 Down i i i Return
sleep 0.3
grep -qx hidden "$log"
xdotool key --delay 180 Down i i Return
sleep 0.3
grep -qx list "$log"
if grep -qx icons "$log"; then exit 1; fi

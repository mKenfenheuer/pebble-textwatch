#!/bin/bash
# Captures the five store screenshots for one platform in the emulator.
# Usage (from the repository root): tools/shots.sh basalt|emery|gabbro
set -u
P=$1; ROOT=$(cd "$(dirname "$0")/.." && pwd); OUT=$ROOT/store/screenshots
mkdir -p "$OUT"; cd "$ROOT"
pebble kill >/dev/null 2>&1; sleep 2
# time | settings
"$ROOT/tools/shot.sh" "$P" 13:25:00 "$OUT/${P}_1.png" 's.lang = 0; s.theme = 0;'
"$ROOT/tools/shot.sh" "$P" 11:47:00 "$OUT/${P}_2.png" 's.lang = 1; s.theme = 1;'
"$ROOT/tools/shot.sh" "$P" 23:45:00 "$OUT/${P}_3.png" 's.lang = 3; s.theme = 2;'
"$ROOT/tools/shot.sh" "$P" 13:35:00 "$OUT/${P}_4.png" 's.lang = 4; s.theme = 3;'
"$ROOT/tools/shot.sh" "$P" 20:15:00 "$OUT/${P}_5.png" 's.lang = 5; s.theme = 4;'

#!/bin/bash
# Captures the five store screenshots for one platform in the emulator.
# Usage (from the repository root): tools/shots.sh basalt|emery|gabbro
set -u
P=$1; ROOT=$(cd "$(dirname "$0")/.." && pwd); OUT=$ROOT/store/screenshots
mkdir -p "$OUT"; cd "$ROOT"
cp src/c/main.c /tmp/main.c.orig
trap 'cp /tmp/main.c.orig src/c/main.c' EXIT
pebble kill >/dev/null 2>&1; sleep 2
# language theme time
CFG=("0 0 13:25:00" "1 1 11:47:00" "3 2 23:45:00" "4 3 13:35:00" "5 4 20:15:00")
n=1
for c in "${CFG[@]}"; do
  set -- $c
  sed -e "s/.lang = words_lang_from_locale(i18n_get_system_locale()),/.lang = $1,/" \
      -e "s/.theme = 0,/.theme = $2,/" /tmp/main.c.orig > src/c/main.c
  pebble build >/dev/null 2>&1 || { echo "build failed"; exit 1; }
  timeout 200 pebble install --emulator "$P" >/dev/null 2>&1
  timeout 20 pebble emu-set-time --emulator "$P" "$3" >/dev/null 2>&1; sleep 2
  timeout 40 pebble screenshot --emulator "$P" --no-open "$OUT/${P}_$n.png" >/dev/null 2>&1 && echo "ok ${P}_$n"
  n=$((n+1))
done

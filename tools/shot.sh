#!/bin/bash
# Builds with fixed settings and captures one emulator screenshot.
# Usage (from the repository root):
#   tools/shot.sh <platform> <time HH:MM:SS> <output.png> '<C assignments on s>'
# Example:
#   tools/shot.sh gabbro 13:25:00 /tmp/a.png 's.lang = 0; s.font = 1; s.high_contrast = true;'
set -u
P=$1; TIME=$2; OUT=$3; SET=$4
ROOT=$(cd "$(dirname "$0")/.." && pwd); cd "$ROOT"
H=src/c/test_settings.h
cp "$H" /tmp/test_settings.h.orig
trap 'cp /tmp/test_settings.h.orig "$H"' EXIT
printf '#pragma once\n#define TEST_SETTINGS(s) do { %s } while (0)\n' "$SET" > "$H"
pebble build >/tmp/shot_build.log 2>&1 || { echo "build failed"; tail -20 /tmp/shot_build.log; exit 1; }
timeout 200 pebble install --emulator "$P" >/tmp/shot_install.log 2>&1 || { echo "install failed"; tail -3 /tmp/shot_install.log; exit 1; }
timeout 20 pebble emu-set-time --emulator "$P" "$TIME" >/dev/null 2>&1; sleep 2
timeout 40 pebble screenshot --emulator "$P" --no-open "$OUT" >/dev/null 2>&1 && echo "ok $OUT"

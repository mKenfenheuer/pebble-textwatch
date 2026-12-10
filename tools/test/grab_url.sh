#!/bin/sh
# Stands in for a browser for `pebble emu-app-config`: stores the URL it opens.
printf '%s' "$1" > "${GRAB_URL_FILE:-/tmp/emu_config_url.txt}"

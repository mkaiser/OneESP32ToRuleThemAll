#!/usr/bin/env bash
# Host tests of wp_core helpers (fork only), built with the ESPHome add-on container's g++.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
C=$(docker ps --format '{{.Names}}' | grep -m1 '_esphome$')
TMP=$(docker exec "$C" mktemp -d)
mkdir -p "$ROOT/dev/test/.stub/esphome/core" && : > "$ROOT/dev/test/.stub/esphome/core/hal.h"
docker cp "$ROOT/dev/test/energy_total_test.cpp" "$C:$TMP/"
docker cp "$ROOT/components/wp_core/energy_total.h" "$C:$TMP/"
docker cp "$ROOT/dev/test/.stub/esphome" "$C:$TMP/"
rm -rf "$ROOT/dev/test/.stub"
docker exec "$C" sh -c "cd $TMP && g++ -std=c++20 -Wall -Wextra -Werror -I. energy_total_test.cpp -o t && ./t; rc=\$?; rm -rf $TMP; exit \$rc"

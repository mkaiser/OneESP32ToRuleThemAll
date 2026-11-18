#!/usr/bin/env bash
# The full gate of this fork (AGENTS.md *Project*): ~10 min, give it a 20 min timeout.
#   bash dev/gate.sh           esphome config + esphome compile + the method's checks
#   bash dev/gate.sh --docs    a docs-only change: the method's checks and the wiki check only
# ESPHome runs in the HA ESPHome add-on and builds the device config
# /config/esphome/heatpump-ttf07c.yaml, which uses this repo's checkout at
# /homeassistant/esphome/OneESP32ToRuleThemAll (not a temp worktree).
set -uo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
DEVICE=/config/esphome/heatpump-ttf07c.yaml
fail=0

if [[ "${1:-}" != --docs ]]; then
    C=$(docker ps --format '{{.Names}}' | grep -m1 '_esphome$')
    if [[ -z "$C" ]]; then
        echo "[gate] FAIL: no ESPHome add-on container running"; fail=1
    else
        for cmd in config compile; do
            echo "[gate] esphome $cmd ($(date '+%H:%M %Z'))"
            out=$(docker exec "$C" esphome "$cmd" "$DEVICE" 2>&1); rc=$?
            echo "$out" | tail -3
            if [[ $rc -ne 0 ]] || grep -q '\[FAILED\]' <<<"$out"; then
                echo "[gate] FAIL: esphome $cmd (exit $rc)"; fail=1; break
            fi
        done
    fi
else
    python3 "$ROOT/.wiki/tools/check.py" || { echo "[gate] FAIL: wiki check"; fail=1; }
fi

echo "[gate] .agents/tools/precommit.sh --all"
bash "$ROOT/.agents/tools/precommit.sh" --all || { echo "[gate] FAIL: method checks"; fail=1; }

[[ $fail -eq 0 ]] && echo "[gate] OK" || echo "[gate] RED"
exit $fail

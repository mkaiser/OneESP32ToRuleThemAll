---
id: T-038
title: "Daily COP lag"
status: Event
assignee: []
created_date: '2026-12-31 15:04'
labels: [firmware, agent-live]
milestone: m-0
dependencies: []
requires:
  - "event: the next hot water run"
priority: low
ordinal: 4000
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Make the daily COP sensors show heat / electricity of the day: `median` in `yaml/templates/wp_cop.yaml` lets only every fifth value through.

Cause (checked 2026-12-31 in ESPHome 2026.12.3's `filter.cpp` and the compiled config): `median:` without options is window 5, send every 5, send first at 1.
The COP is recalculated when either counter arrives (heat and electricity up to 1.5 s apart), so the first result of a poll uses one old value; the right one
that follows is swallowed. After a boot the first, wrong value is published and stays for four more. Upstream's template since `bbce570` (2025-01-23, "Avoid peaks").

Shown / true at the end of the day, 22 to 31 December: hot water 2.84/3.12, 2.84/3.30, 3.30/2.98, 3.30/3.62, 3.30/2.61, 2.98/3.10, 4.36/2.62, 1.05/3.63 (days
without hot water left out); heating up to 0.45 too low. The lifetime COPs use the same template but hardly move: right to 0.01.

Fix: `debounce: 5s` instead of `or` (throttle, delta) and `median`, the `clamp` stays. Replayed on the ten days: exact every evening, 1 to 4 updates a day for hot water,
10 to 14 for heating. The first value of a run can still be off for an hour (the heat pump updates its counters hourly).
Shared code: the behaviour of upstream's other models changes, so a commit of its own (like the error code 0 fix), after the maintainer's go.
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2026-12-31: maintainer's go. Template changed (`debounce: 5s`), config compare: only the filters of the four COP sensors differ, gate green (compiled).
  Not flashed, not committed. Next: flash after the midnight check of the energy totals (from 00:20 on 2027-01-01), then compare the daily COP with
  heat / electricity after a heating and a hot water run.
- 2026-12-31: Home Assistant shows the COP over 7 days instead (house repo, `packages/waermepumpe.yaml`); the daily sensors stay, off the dashboard.
- 2026-12-31 16:05 CET: 7-day COP live since the HA restart 16:03 (5.69 heating, 3.11 hot water; independent calculation 5.71 / 3.11), dashboard switched
  (backup in the house repo: `backups/2026-12-31-dashboard-warmepumpe.json`). Firmware compiled, flash approved for after the midnight check: one-shot session job
  0d839cea at 00:27 (gone if the session ends: then do the check of T-034 (Rebase onto upstream) and flash by hand). Running: house gate again
  after 16:10 (red at 16:04 only because EMHASS publishes its sensors 5 min after a restart; owed: that trap in the house AGENTS.md).
  Uncommitted, house: `configuration.yaml`, `packages/waermepumpe.yaml`, `.wiki/wiki/energy.md`, `.wiki/wiki/log.md` (also the Fernseher entry in the
  Energy dashboard). Uncommitted, fork: `yaml/templates/wp_cop.yaml` (own commit), root wiki history and log, `dev/development.md`, T-034 (Rebase onto upstream), T-037 (Compressor power), this file.
- 2026-12-31 16:12 CET: house gate green, unattended 16:10:30 update of the 7-day COP confirmed. Asked the maintainer: commit and push the house changes
  (open). Next: the 00:27 check and flash, then commit the template.
- 2026-12-31 16:56 CET: uncommitted in the house repo besides the 7-day COP: `packages/licht_energie.yaml` (subgroup Weihnachtsbeleuchtung), `.wiki/wiki/lights-inventory.md`;
  Energy dashboard: Heizkreispumpe moved from Heizung to Wärmepumpe (backup `backups/2026-12-31-energy-prefs-2.json`). House gate green. Commit and push of
  the house changes: asked, open.
- 2026-12-31 18:20 CET: house repo, Energy dashboard: new level "Heizen und Kühlen" (compressor heating + Heizkreispumpe, `packages/waermepumpe.yaml`, history imported
  from 2025-12-22, 374 days match; backup `backups/2026-12-31-energy-prefs-3.json`), Waschmaschine live power. Next: session job 10e774e6 at 19:07 checks the first
  hourly row (by hand: `python3 /tmp/fwcmp/adj.py` in the house repo, no jump at 18:00). Uncommitted, house: `configuration.yaml`, `packages/waermepumpe.yaml`,
  `packages/licht_energie.yaml`, wiki energy, lights-inventory, log. Gate green; commit and push asked, open.
- 2026-12-31 19:07 CET: first hourly row of "Heizen und Kühlen" checked: no jump, Energy settings without issues; that check is done. Open: commit and push of the
  house changes (asked), the 00:27 check and flash.
- 2026-12-31 22:15 CET: house changes committed and pushed (house repo ea325b2); only the fork is uncommitted now. Offered to the maintainer, open: T-036 (Dashboard device link),
  T-031 (Memory sweep; inbox empty), archiving T-037 (Compressor power), the house's wiki cleanup, T-029 (Code review; its code changes stay out of tonight's flash).
- 2027-01-01 00:27 CET: not flashed yet, waits for the midnight check of T-034 (Rebase onto upstream) (electricity total at 01:04). 7-day COP over midnight plausible
  (5.70 to 5.72, 3.11 to 3.01: 25 December dropped out).
- 2027-01-01 01:06 CET: flashed (compressor off), no error in the log, energy totals unchanged, emulation active again 01:11. Empty since the boot, harmless: the seven Heizprogramm
  texts and `number.heatpump_heizen_eco_temperatur` (HK1 answers them only while the emulation is off; chance at each boot), the CAN frame rates for 10 min, the daily COP
  until 0.5 kWh are used. Next: after a heating and a hot water run compare
  `sensor.heatpump_cop_*_tag` with heat / electricity of the day; then commit the template as its own commit (maintainer's OK).
- 2027-01-01 01:20 CET: the comparison runs as session job 017ca910 at 17:13 (gone if the session ends: then by hand, read-only). Uncommitted in the fork: `yaml/templates/wp_cop.yaml`
  (own commit), root wiki history and log, `dev/development.md`, TTF07 C device page, T-034 (Rebase onto upstream), T-037 (Compressor power), this file, SUMMARY.md.
- 2027-01-01 12:29 CET: heating confirmed: 7 values since the flash equal heat / electricity, each 5.0 s after the readings (`python3 /tmp/fwcmp/copcheck.py`). Hot water open:
  no run yet. Next: the 17:13 check, then commit and push (ask).
- 2027-01-01 13:00 CET: session closed, the session job for 17:13 is gone. Left, read-only, after the next hot water run (recorder keeps 10 days): each value of `sensor.heatpump_cop_warmwasser_tag`
  = `sensor.heatpump_warmeertrag_warmwasser_tag` / `sensor.heatpump_el_energieaufnahme_warmwasser_tag` at that moment, 5 s after the readings; and the two hot water totals rise with
  the day counters. Passed: archive, and ask the maintainer whether T-014 (Daily COP check) is still needed. Committed locally; push: ask.
- 2027-01-01 19:54 CET: hot water confirmed: run 13:53 to 14:47, COP 3.048 = 8.082 / 2.652 kWh, published 15:04:07, 5.0 s after the readings; the two totals rose by the same
  2.65 and 8.08 kWh. All heating values of the day equal heat / electricity too. Done, archived.
<!-- SECTION:NOTES:END -->

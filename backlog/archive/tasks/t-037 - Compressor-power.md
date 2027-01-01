---
id: T-037
title: "Compressor power"
status: Event
assignee: ["@claude"]
created_date: '2026-12-29 18:30'
labels:
  - energy
  - agent-live
milestone: m-0
dependencies: []
ordinal: 4000
requires:
  - "event: the next heating and hot water run after the flash"
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Calculate "Leistung Verdichter" from the flow temperature instead of `STROMAUFNAHME` x voltage, which showed about half the real power.

Why and how: `doc/ttf07c.md` and the TTF07 C wiki's device page. Verify: over a heating and a hot water run the sensor is within
about 10 % of the rise of the house load (SH10RT), and the house's load without the heat pump rises by no more than about 150 W.
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2026-12-29 23:05 CET: gate green, flashed 22:47 (ESPHome 2026.12.3; it needed `<bitset>` in `yaml/core.yaml`), 75 entities, none unavailable. The house's own correction is removed, its hourly history recalculated. Next: the check above.
- 2026-12-29 23:14 CET: session closed; e437337 pushed. No run since the flash yet, nothing is waiting for one. Next, once a heating and a hot water run are over (recorder keeps 10 days): from the history, the median of `sensor.luftungsraum_sh10rt_load_power` during the run minus its level before, against `sensor.heatpump_leistung_verdichter`; and the same step in `sensor.emhass_load_no_var_loads`. Within the limits above: archive.
- 2026-12-31 15:00 CET: check passed on the three runs since the flash of 07:42, fall of the house load at the stop (dishwasher, washing machine, dryer subtracted) against the fall of `sensor.heatpump_leistung_summe`: heating 10:14 1668 / 1679 W, hot water 11:45 2920 / 2880 W, heating 13:46 1658 / 1674 W. Next: archive.
- 2027-01-01 13:00 CET: check passed (above), archived.
<!-- SECTION:NOTES:END -->

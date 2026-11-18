---
id: T-035
title: "Daily energy lag"
status: Done
assignee: ["@claude"]
created_date: '2026-12-04 11:30'
labels: [energy, agent-live]
milestone: m-0
dependencies: []
ordinal: 9000
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Make the heat pump's energy counters rise during the day instead of jumping once at 00:00, so HA's daily energy figures land on the right day.

Found 2026-12-04 in the house config (Energy dashboard, energy-flow card on "Quick Overview"):
`sensor.heatpump_el_energieaufnahme_heizen` and `_warmwasser` (from `EL_ENERGIEAUFNAHME_*_SUM_MWH`, whole kWh) step
by the previous day's total at 00:00 (+16/+18/+18 kWh Heizen, +3/+4/+3 kWh Warmwasser on 02.–04.12.), and so does
`sensor.hwr_warmepumpe_energie_summe_kwh` (their sum plus ~0.02 kWh/h). HA books each day's heat pump consumption
on the next day. The controller also reports today's values (`EL_ENERGIEAUFNAHME_{WW,HEIZ}_TAG_{WH,KWH}`,
`components/wp_core/property.h`): total = SUM (state at 00:00) + TAG may give a counter that rises during the day.

To check: how often TAG updates and at what resolution; that SUM and TAG change over at 00:00 without a double
count or a dip (a `total_increasing` sensor that dips resets the statistic); the HA side keeps its entity IDs
(`heatpump_el_energieaufnahme_*`, `hwr_warmepumpe_energie_summe_kwh`; the house's Energy settings use them).
Result into the fork's wiki.

Test before relying on it (in this order):
1. Host test of `EnergyTotal`: `bash dev/test/run.sh` (both changeover orders, no-remainder reset, a day under
   1 kWh, the 2 h hold timeout, no day counter, NaN inputs).
2. Flash only with the maintainer's OK; right after: the four totals (`sensor.heatpump_el_energieaufnahme_*`,
   `sensor.heatpump_warmeertrag_*`) step up once by today's TAG (~1 kWh electrical) and stay MWh, no `unavailable`
   beyond the reboot; `sensor.hwr_warmepumpe_energie_summe_kwh` follows.
3. During the day: the totals rise at the hh:04 polls while the compressor runs.
4. Across the next midnight (history 23:00–00:30): no dip, the step of the day is not counted twice, the hold lasts
   at most ~15 min; next morning the Energy dashboard books the heat pump on the day it ran.
A failed step: flash the previous build (fork HEAD without this change) and record what was seen.
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2026-12-04: measured (wiki source `2026-12-04-energy-counters-midnight`): TAG changes about hourly in Wh, SUM once a day in whole kWh; upstream's day sensor dipped to -0.147 kWh on 12-03 00:04. Built `EnergyTotal` (`components/wp_core/energy_total.h`) and wired it in `yaml/ttf07_wpm3i.yaml` for El Energieaufnahme and Wärmeertrag Heizen/Warmwasser: SUM + TAG, held at the changeover until SUM rose and TAG's kWh fell (2 h timeout), never decreasing. Entities and MWh scale unchanged. Wiki: device page, registers, firmware history, log; guide `doc/ttf07c.md`.
- 2026-12-04 12:21: `esphome compile` OK, precommit OK; not flashed (the OTA upload was refused by the session's permission check). Uncommitted: the files above. Next: flash (`docker exec $C esphome upload --device 192.168.178.37 /config/esphome/heatpump-ttf07c.yaml`), then check: the four totals rise with TAG at hh:04; after the next midnight, history of `sensor.heatpump_el_energieaufnahme_heizen` 23:00–00:30 has no dip and one day's energy, not two; HA Energy books the heat pump on the right day. Then fold the change into its topic commit and Done.
- 2026-12-04 12:40: test 1 passed (`bash dev/test/run.sh`: OK). Maintainer: test first, evaluate the disruption against upstream before flashing; the task stays in the fork's backlog (it was already here). Waiting for the OK to flash.
- 2026-12-04 13:20: maintainer's OK; added the fallback (SUM alone until TAG has answered), test 1 OK, compiled, flashed 13:19:54. Test 2 OK: El Energieaufnahme Heizen 13.390000 → 13.390435, Warmwasser 5.256000 → 5.256623, Wärmeertrag Heizen 78.102997 → 78.103661, Warmwasser 15.474000 → 15.474249 MWh (= today's TAG), Energie Summe kWh 18654.62 → 18655.68; unavailable only for the reboot; Heizungssteuerung "Prüfung läuft" after the boot as usual. Next: tests 3 and 4 (tonight 23:00–00:30 and the Energy dashboard on 05.12.); then fold into the topic commit and Done. Uncommitted: all files of this task.
- 2026-12-06 21:30: tests 3 and 4 passed (HA history and daily statistics 04.12 13:15 – 06.12 21:19, wiki source `2026-12-06-energy-totals-after-flash`): totals rise at the hh:04 polls; changeovers 05.12 (compressor off, nothing visible) and 06.12 (held 00:04–00:20, then +0.88 kWh) without a dip or a double count; daily Heizen/WW 05.12 10.7/5.0 kWh against ~30 kWh for the house. Remains by design: energy after the last hourly TAG update before midnight lands on the next day (~1 kWh). The flash day 04.12 holds 03.12's step plus its own energy (25.7 kWh); its statistics are the house config's matter. The change is in 5ddb0b1. Done; wiki: device page, firmware history, source, log; guide `doc/ttf07c.md`.
<!-- SECTION:NOTES:END -->

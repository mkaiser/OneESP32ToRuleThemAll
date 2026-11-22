---
title: "Energy totals after the EnergyTotal flash (2026-12-04 – 2026-12-06)"
type: source
tags: [energy]
created: 2026-12-06
source_path: ../raw/2026-12-06-energy-totals-after-flash.md
---

# Energy totals after the EnergyTotal flash (2026-12-04 – 2026-12-06)

Raw note: `raw/2026-12-06-energy-totals-after-flash.md`.

Two days and two midnights of HA history and daily statistics of the energy totals after `EnergyTotal` went live: the live check of T-035 (Daily energy lag).

Key facts:
- The totals rise at the hh:04 polls while the compressor runs; no value ever fell, no `unavailable` beyond the reboot.
- No step of a whole day's energy at midnight; on 05.12 → 06.12 the total was held from 00:04 and went on at 00:20 (+0.88 kWh).
- What the compressor uses after the last hourly update of the day (hh:04 before midnight) is booked after midnight: 0.88 kWh on 06.12.
- The day of the flash (04.12) holds the previous day's midnight step plus its own energy (25.7 kWh against ~15.6 kWh for the whole house); from 05.12 on each day carries its own energy.
- Upstream's day sensor is not the raw day counter: 9.14 kWh against a total that rose 10.14 kWh on 06.12.

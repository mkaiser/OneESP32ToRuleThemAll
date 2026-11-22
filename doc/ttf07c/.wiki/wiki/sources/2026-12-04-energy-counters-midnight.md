---
title: "Energy counters around midnight (2026-12-04)"
type: source
tags: [energy, registers]
created: 2026-12-04
source_path: ../raw/2026-12-04-energy-counters-midnight.md
---

# Energy counters around midnight (2026-12-04)

Raw note: `raw/2026-12-04-energy-counters-midnight.md`.

Three days of HA history of the electrical energy totals (SUM) and day counters (TAG), and an ESP log of the TAG registers, to see how the controller books a day's energy.

Key facts:
- SUM (`0x091c/0x091d`, `0x0920/0x0921`, Wärmeertrag alike) changes once a day, at the controller's midnight, by the day's energy in whole kWh.
- TAG (`0x091a/0x091b`, `0x091e/0x091f`, Wärmeertrag alike) changes about once an hour, in Wh.
- After the changeover TAG's kWh register is 0 and its Wh register holds a value under 1 kWh, probably the remainder SUM did not take (unconfirmed).
- Upstream's daily sensor loses the last hour of the day and dipped to -0.147 kWh after midnight.
- The controller clock runs about one minute ahead of HA.

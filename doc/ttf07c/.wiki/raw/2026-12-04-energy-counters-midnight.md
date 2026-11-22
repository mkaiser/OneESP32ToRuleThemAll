# Energy counters around midnight (2026-12-04)

Sources: Home Assistant history (REST `history/period`, 2026-12-02 00:00 – 2026-12-04 13:00 CET) of
`sensor.heatpump_el_energieaufnahme_{heizen,warmwasser}` (SUM, MWh) and `..._tag` (TAG, kWh, upstream's
`wp_daily_energy_combined`), and the ESPHome log of `heatpump-ttf07c` (2026-12-04 12:13:40–12:15:20 CET).
Times CET.

## SUM steps once a day, in whole kWh

| Sensor | Before | After | When seen (15 min poll) |
|---|---|---|---|
| El Energieaufnahme Heizen | 13.338 | 13.354 (+16 kWh) | 12-02 00:16:31 |
| | 13.354 | 13.372 (+18 kWh) | 12-03 00:16:30 |
| | 13.372 | 13.390 (+18 kWh) | 12-04 00:16:30 |
| El Energieaufnahme Warmwasser | 5.246 | 5.249 (+3) | 12-02 00:01:35 |
| | 5.249 | 5.253 (+4) | 12-03 00:01:35 |
| | 5.253 | 5.256 (+3) | 12-04 00:01:34 |

No other change during the day. Wärmeertrag Heizen/Warmwasser last changed 12-04 00:01:31 / 00:16:15, the same way.

## TAG rises hourly, in Wh

"El Energieaufnahme Heizen Tag" changed once an hour, always at the ESP's poll at hh:04 (polls run every 5 min at
minute 4/5), e.g. 12-03: 01:04 1.043, 03:04 2.602, 04:04 2.981, 05:04 3.984 … 22:04 17.781, 23:04 18.187 kWh. The
controller updates the day counters about once an hour, shortly before hh:04.

## Changeover

- 12-03 00:04: "Heizen Tag" = -0.147 kWh (upstream's offset logic: a `total_increasing` sensor below zero).
- 12-02 last value 16.726 kWh (23:04), SUM step +18 kWh; 12-03 last value 18.187 kWh (23:04), SUM step +18 kWh.
- 12-04 00:04 – 12:14: "Heizen Tag" 2.98e-08, "Warmwasser Tag" 0.0: unchanged for 12 h. The compressor was off
  since 12-03 22:14 (outside 6.3 °C, flow at setpoint, Programmschalter Eco).
- ESP log 12:14:01–12:14:03: `EL_ENERGIEAUFNAHME_WW_TAG_WH` 623, `_WW_TAG_KWH` 0, `_HEIZ_TAG_WH` 435,
  `_HEIZ_TAG_KWH` 0, `WAERMEERTRAG_WW_TAG_WH` 249 / `_KWH` 0, `WAERMEERTRAG_HEIZ_TAG_WH` 666 / `_KWH` 0. With no
  consumption since before midnight, the day counters hold a Wh value under 1 kWh after the changeover: probably the
  remainder the SUM step (whole kWh) did not take (unconfirmed).
- Manager `MINUTE` (`0x0126`) written to the panel: 15 at 12:14:03, 16 at 12:15:03: the controller clock is about
  one minute ahead of HA.

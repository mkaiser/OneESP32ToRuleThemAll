# Energy totals after the EnergyTotal flash (2026-12-04 – 2026-12-06)

Sources: Home Assistant history (REST `history/period`, 2026-12-04 13:15 – 2026-12-06 21:19 CET) of
`sensor.heatpump_el_energieaufnahme_{heizen,warmwasser}`, `sensor.heatpump_warmeertrag_{heizen,warmwasser}` (MWh)
and the house's `sensor.hwr_warmepumpe_energie_summe_kwh`; HA long-term statistics (`recorder/statistics_during_period`,
period day, change in kWh); HA states of 2026-12-06 21:19. Flashed 2026-12-04 13:19:54. Times CET.

## During the day
El Energieaufnahme Heizen (kWh): 04.12 13:20 13390.435, 17:04 13392.149, 18:04 13392.338, 21:04 13392.345,
22:04 13393.576; 05.12 02:04 13394.462, 03:04 13395.490 … 20:04 13403.582, 23:04 13404.310; 06.12 00:20 13405.193,
02:04 13405.378 … 20:04 13414.451. Changes only at the hh:04 poll (once 10:03), steps 0.008–1.65 kWh.
Warmwasser (kWh): 04.12 13:20 5256.623; 05.12 04:04 5259.126, 14:04 5261.555, 15:04 5261.595; no change on 06.12
(the controller's "El Energieaufnahme Warmwasser Tag" was 0.0 kWh at 21:19: no hot water run that day).
Wärmeertrag Warmwasser alike: 05.12 04:04 +6.7, 14:04 +7.6 kWh, no change on 06.12. No `unavailable`/`unknown`
after the reboot, no value lower than the one before on any of the four.

## Changeovers
- 04.12 → 05.12: no change between 22:04 (13393.576) and 02:04; the compressor was off around midnight.
- 05.12 → 06.12: Heizen 23:04 13404.310, then 00:20:01 13405.193 (+0.883); nothing published between (held from
  the 00:04 poll). "Energie Summe kWh" +0.885 at 00:20:53. No step of a whole day's energy at either midnight.
- 06.12 21:19: upstream's day sensor "El Energieaufnahme Heizen Tag" 9.14 kWh; the total had risen 10.14 kWh since
  00:00 (the 0.88 kWh at 00:20 included).

## Daily statistics (change, kWh)
| Day | Heizen | Warmwasser | Energie Summe kWh |
|---|---|---|---|
| 01.12 | 8.0 | 3.0 | 11.5 |
| 02.12 | 16.0 | 3.0 | 19.5 |
| 03.12 | 18.0 | 4.0 | 22.5 |
| 04.12 (flash) | 21.6 | 3.6 | 25.7 |
| 05.12 | 10.7 | 5.0 | 16.2 |
| 06.12 (to 21:19) | 10.1 | 0.0 | 10.6 |

House on 04.12: grid import 13.1 + PV 2.6 + battery 0.0 − charge 0.1 ≈ 15.6 kWh, less than the heat pump's 25.7:
04.12 holds 03.12's step (+18/+3 kWh at 00:16, old firmware) plus its own energy. 05.12: ≈ 30.2 kWh house.

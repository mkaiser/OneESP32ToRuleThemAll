---
title: "Firmware history and decisions"
type: concept
tags: [firmware, decisions]
created: 2026-11-18
---

# Firmware history and decisions

See also: Device (`doc/ttf07c/.wiki/wiki/device-heatpump-ttf07c.md`), development (`dev/development.md`) (branches and commit topics).

## Old implementation (branch `archive/ttf07-old`, named `ttf07` until 2026-11-18; used until 2026-11-15)

- Based on upstream before its restructuring: `src/*.h` included directly, everything in one `yaml/ttf07.yaml`
  (597 lines). Self-contained; did not use upstream's base files.
- Introduced: WPM3i node (`0x480`) for Betriebsstatus and Programmschalter, power/energy split, COP, operating hours,
  cooling switch, debug sensors, detailed CAN logging.
- Last commits: cooling properties and controls (`35e8ebe`); build fix for ESPHome 2026.10 (`8dc6529`), which
  replaced `raw_state` with `get_raw_state()` and removed `typeid` from `SimpleVariant` (ESPHome builds with `-fno-rtti`).

## Port to upstream (branch `ttf07-port`, 2026-11-15)

Upstream had moved on by 66 commits: `src/` became the external component `components/wp_core`, the yaml was split
into `core.yaml` → family base → device file plus `templates/`, and CAN nodes became configurable (`CanNode::*`).
A commit-by-commit rebase conflicted in 13 files on the first commit, so the work was ported in one go onto
upstream `master`, then split into topic commits.

Decisions:
- **Separate device file** `yaml/ttf07_wpm3i.yaml`; upstream's `yaml/ttf07.yaml` is unchanged. This keeps upstream
  updates easy and the WPM3i variant explicit.
- **WPM3i = `CanNode::Manager` at `0x480`** (upstream uses Manager for the same WPM in the WPL configs); no new node.
- **Keep the HA display names** through optional `sensor_name`/`sensor_id` template parameters (defaults keep
  upstream's behaviour), so no HA history is lost. Replaced 2026-11-18: template entities are named by id like
  upstream, German names come from the optional package `yaml/names/ttf07_wpm3i_de.yaml` (`!extend`), which keeps
  the same HA entities; debug sensors by address in `yaml/ttf07_wpm3i_debug.yaml`.
- **Upstream names for known addresses** (`QUELLE_IST`, `HEISSGAS_TEMP`, `LAUFZEIT_*`, `LEISTUNG_*PUMPE`, …).
- **Don't send room temperature/humidity from HA** (core.yaml would every minute; removed with `!remove`), as in the
  old firmware.
- **Arduino framework kept** on the ESP32-C3, to keep the change small.
- Detailed CAN logging re-implemented on upstream's code (optional sender ID parameter for `processCanMessage`).

Dropped or changed compared to the old firmware:
- COP: only the 1–10 limit and a 5 s wait until heat and electricity are both in (`yaml/templates/wp_cop.yaml`). Upstream's bare `median` publishes every
  fifth value only, so the daily COP was off by days.
- Time sync: weekly (Sunday 03:05, HA time), not daily via SNTP; it now also sends the seconds.
- The cooling switch no longer writes "off" at boot (`restore_mode: DISABLED`).
- "Einphasiger Betrieb" is a binary sensor (bool property).

Verified after the flash (2026-11-15): all values plausible, no writes from the ESP at boot, 119 of 123 entity
names unchanged. The only firmware-caused difference was the missing `0x100` node for three debug sensors
(raw: `doc/ttf07c/.wiki/raw/2026-11-15-ha-history-observations.md`).

## 2026-11-16: emulation in daily use, esp-idf

- FEK emulation with flow setpoint passed its test and is the selected heating control (Heating control: `doc/ttf07c/.wiki/wiki/heating-control.md`).
- The emulation answers reads addressed to HK1 (the panel lagged ~10 s per screen without it).
- **Framework esp-idf** (decision: follow upstream). The Arduino decision of the port is reverted; the switch was
  one line in the device file plus an OTA flash, no code changes needed.
- Core: writes from the control panel (`CanNode::Bedienteil`) update the addressed node's entity at once.
- Deprecated "Energie Summe" removed; FEK protocol properties named (`KESSELSOLLTEMP`, …).
- Flashing while emulating: the WPM3i keeps HK1 reserved until its next presence check, so the emulation pauses for
  up to 8 min (observed 1–5 min); the compressor is not affected.

## 2026-11-20: Nachheizstufe
- Text sensor "Nachheizstufe" (`NHZ_STUFE`: Aus / Stufe 1-3 = 3, 6, 9 kW) from the `0x4e5e` bits; Nachheizregister 1-3
  stay as they are (HA history). The three entities are stages of one heater, only one is on at a time, so one tile shows it
  (Betriebsstatus: `doc/ttf07c/.wiki/wiki/betriebsstatus.md`).

## 2026-11-22: phase always Komfort, cooling numbers unknown, MFG software

- The FEK emulation always sends phase Komfort (`0x0058` = `0x0200`); "FEK Emulation Betriebsart" Eco only selects
  the Eco temperature. Reason: in phase Eco the WPM3i switches the heating circuit pump off whatever the setpoint
  (test 2026-11-22, heating control: `doc/ttf07c/.wiki/wiki/heating-control.md`).
- `wp_number` option `no_value_unknown` (default off, upstream behaviour unchanged): the TTF07 C cooling numbers
  publish `0x8000` as unknown instead of -3276.8.
- `0x000A` = `DATUM`, `0xFE4C` = `MFG_SOFTWARE` (sensor "Software MFG").

## 2026-12-03: rebase onto upstream, Fehlermeldung as text

- Rebased onto upstream with its error-code mapping: `FEHLERMELDUNG` (`0x0001`) is now a text sensor on every TXX
  model, so on the TTF07 C "Fehlermeldung" is a new HA entity (text) and the old number sensor's history ends (it
  was always 0). Upstream's WPL/TTF error table had no entry for 0 ("Unknown" without an error); the fork adds
  0 = "OK" as a shared-code fix for upstream (first commit of the stack). Maintainer's decision.
- The Antilegionellen start checks "Fehlernummer" (`0x1388`, the WPM3i's active error) instead of `FEHLERMELDUNG`,
  which stays 0 on this manager; with no error number received yet it does not start. Maintainer's approval
  (writes: `doc/ttf07c/.wiki/wiki/writes.md`).

## 2026-12-04: energy totals include today (T-035 (Daily energy lag))

- The TTF07 C's lifetime energy sensors (El Energieaufnahme and Wärmeertrag Heizen/Warmwasser) publish SUM + TAG
  through `EnergyTotal` (`components/wp_core/energy_total.h`, opt-in; wired in `yaml/ttf07_wpm3i.yaml`). Before, they stepped at 00:00 by the previous day and
  HA's Energy dashboard booked every heat pump day one day late. Entities, names and the MWh scale stay, so the HA
  statistics continue (rule: [entity names](entity-names.md)).
- Changeover: held from the first sign (SUM rises or TAG's kWh falls) until both are seen, then continued from the
  new SUM; a hold ends after 2 h anyway (read glitch, reboot in the window). The output never decreases. The order
  of the two at the controller's midnight was not measured; the design does not depend on it. Until the day counter
  has answered (after a boot), the total is SUM alone, as upstream: a missing TAG never silences the sensors.
- Wärmeertrag too, so the lifetime COP divides like by like.
- Upstream's day sensors ("… Tag", `wp_daily_energy_combined`) are unchanged: they still lose the hour before
  midnight.
- Checked live over the midnights of 2026-12-05 and 2026-12-06: the totals rise at the hh:04 polls, no dip, no
  double count, held 00:04–00:20; the day of the flash holds two days. Details:
  `doc/ttf07c/.wiki/wiki/sources/2026-12-06-energy-totals-after-flash.md`.

## 2026-12-31: rebase onto upstream's monotonic totals

- Upstream's `wp_generic_combined` now publishes a value only above the published one. The published totals include
  today's energy, so the new SUM after midnight never got through and `EnergyTotal` would have stood still from the first
  midnight (simulated with the real class). The device file now feeds both counters into `EnergyTotal` on reception, and
  the SUM sensors' filters only publish the total; upstream's templates stay as they are.
- Upstream's day sensors ("… Tag") no longer dip below 0 after midnight: the same guard drops lower values.
- The fork's own `<bitset>` include is gone: upstream has it.

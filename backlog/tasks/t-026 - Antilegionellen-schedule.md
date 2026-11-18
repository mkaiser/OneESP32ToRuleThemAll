---
id: T-026
title: "Antilegionellen schedule"
status: Go
assignee: []
created_date: '2026-12-02 12:00'
labels:
  - heatpump
  - agent-live
milestone: m-0
dependencies: []
requires:
  - "go: the maintainer schedules the run"
ordinal: 1000
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Run an Antilegionellen disinfection at a chosen time from the dashboard.

Run an Antilegionellen disinfection at a chosen time from the dashboard: the planned run of 2026-11-22
21:30 heated, but the ESP reported "Fehler: Start nicht erkannt" (the start waited for the compressor lock-out); fixed
and flashed 21:54. Next: a new planned run (check it from the HA history), abort test during a real run, `0x005E` in
an ordinary hot water run, then the live dashboard entities and "Antilegionellen Lauf"
(plan below). Requires: the maintainer schedules the run.
<!-- SECTION:DESCRIPTION:END -->

## Implementation Plan

<!-- SECTION:PLAN:BEGIN -->
# Plan: schedule an Antilegionellen run from the dashboard (T-026 (Antilegionellen schedule)), 2026-11-22

T-026 (Antilegionellen schedule). Facts: [heating control](../../doc/ttf07c/.wiki/wiki/heating-control.md#antilegionellen-run-2026-11-22-1834-nhz-fuses-on)
(start 01:00 panel time, end at NHZ flow 70 °C, ~50 min, heating back after the 60 min lock-out).

**Goal:** a one-off date/time on the dashboard starts a disinfection at that time; the ESP does it.

**Decisions (maintainer, 2026-11-22):** any start time via clock shift (00:58 trick); a "next date" picker (one-off);
logic in the ESP firmware. Plan approved 2026-11-22 ~20:30. The new automatic writes still need the explicit approval
before the flash (rule "The heat pump is live").

## Why the clock shift: is the 01:00 start a register? (2026-11-22 20:29, CAN read requests only)

**No candidate found. 01:00 is most likely fixed in the WPM3i**, so shifting the clock stays the only way to choose
the start time.

| Checked | Result |
|---|---|
| The 4 hidden reads of the panel page Warmwasser > Grundeinstellung (`0x0135`, `0xFDBA`, `0xFDB9`, `0x0181`), on the Kessel and the Manager | all `0x8000` (no value) |
| Legionella addresses of other models in `property.h` (`0x0586` ANTILEGIONELLEN, `0x0587` WW_TEMP_LEGIONELLEN, `0x4F28`) | `0x8000` on both nodes |
| Neighbours of `0x0101` (`0x0100`–`0x010B`) | Kessel all `0x8000` (`0x0100` no answer); Manager all `0x8000` except `0x0109` = 0 |
| Unknown registers with constant values in the 24 h capture (2026-11-18/19) | only `0x0074` = 1 and `0x06AF` = 1 could mean "1 o'clock". Neither is a setting: `0x0074` is read only in the Diagnose (status) menus; `0x06AF` is written by the panel every minute (keep-alive-like). Proving it needs a write → not done |
| Warmwasserprogramm | empty (WW Modus Eco), so no program window drives 01:00 |
| Panel | Grundeinstellung shows only EIN/AUS for Antilegionellen; there is no time line anywhere in the documented menus |

The ingest adds these rows to the registers page: `0x0135`/`0xFDBA`/`0xFDB9`/`0x0181` move to "no value".


## Antilegionellen scheduling: design (ESP firmware, `yaml/ttf07_wpm3i.yaml`)

Entities are defined directly in the device file, so they get readable names (entity-names rule):

| Entity | Type | Purpose |
|---|---|---|
| Antilegionellen Start | `datetime` template, `type: datetime`, optimistic, `restore_value` | next run (one-off); cleared after it starts |
| Antilegionellen jetzt starten | button | start immediately |
| Antilegionellen abbrechen | button | abort a running/planned run |
| Antilegionellen Status | text_sensor | Aus / Geplant / Startet / Läuft / Beendet / Abgebrochen / Fehler |
| Antilegionellen letzter Lauf | text_sensor (or timestamp sensor) | end time + how it ended |

Logic: one `script` `antilegionellen_run` (mode single). State lives in `globals` with `restore_value`, so a reboot
during a run still cleans up.
1. **Guards:** error 0 (`FEHLERMELDUNG`), no hot water run, HA time valid, NHZ flow sensor present. Otherwise status
   is "Fehler" and nothing is written.
2. **Start writes** (same as T-021): `queueTransmission(Kessel, ANTILEGIONELLEN, 0x0100)`, then the clock to 00:58:00
   (`kSEKUNDE`/`kMINUTE`/`kSTUNDE` with `toggleEndianness`, like `syncTime` in `components/wp_core/util.cpp`).
   - Status is "Startet".
3. **Start check:** within 5 min `WARMWASSERBEREITUNG` or valve (`0xFE1D`) on means "Läuft". If not, go to cleanup with
   "Fehler".
4. **End:** `WARMWASSERBEREITUNG` goes on → off while running (identified signals; `0x005E` is only plausible, so it is
   not used).
5. **Cleanup** (always: end, abort, error, timeout, boot with `al_active`):
   - `syncTime(homeassistant_time)`;
   - `ANTILEGIONELLEN` = 0;
   - store the end time and reason.
6. **Timeout 3 h** (today 50 min) or the abort button:
   - Programmschalter "Bereitschaft";
   - after 60 s, back to the previous value;
   - then cleanup.
   - This is the T-021-proven abort.
7. **Scheduler:** the existing `interval: 60s` (or a new one) starts the script when `now >= Antilegionellen Start`
   and it is set, then clears it.

Reused:
- `syncTime`, `queueTransmission`, `toggleEndianness`;
- the `PROGRAMMSCHALTER` select (`wp_select.yaml`);
- the `WARMWASSERBEREITUNG` / `NHZ_STUFE` callbacks on `kBETRIEBS_STATUS_WPM`;
- the `homeassistant_time` id from `yaml/core.yaml`.

Side effects to note in the docs:
- The panel clock is ~1 h off during a run. Effect on WW Modus Komfort/Eco (00:00–24:00 or no window): none.
- The weekly 03:05 Sunday sync could hit a run. Harmless: the run ends on temperature.
- Open test: does syncing the clock right after the start keep the run going? If yes, sync at "Läuft" instead of at
  the end.

## Approval and docs

- New **automatic writes** (`0x0101`, the clock, the Programmschalter on abort) go to writes.md "Automatic writes
  (approved)". They need the maintainer's explicit approval, which I'll ask for before the flash.
- `doc/ttf07c.md`: a section "Antilegionellen schedule".
- heating-control.md: a link to it.
- `doc/ttf07c/dashboard-example` and `images/` are regenerated with the tools (do not hand-edit).
- Live dashboard (`lovelace.dashboard_warmepumpe`): one card with the datetime, both buttons, the status and the last
  run.
- Commit: yaml → commit 10, guide → 12, wiki → 12b; a new TODO item for the first real test.

## Verification

1. `esphome config` and `esphome compile` (gate).
2. Flash on the maintainer's go (announce it; HK1 stays reserved up to ~8 min after the reboot).
3. Dry run: set the start 2 min ahead.
   - Check: status Geplant → Startet → Läuft;
   - the CAN capture shows `0x0101` = `0x0100` and the clock 00:58;
   - valve 100 % at "01:00".
4. Let it end by itself.
   - Check: status Beendet;
   - `syncTime` sent and the panel clock correct;
   - `0x0101` = 0 confirmed by the Kessel read-back;
   - heating resumes after the lock-out.
5. Abort test on a second run: the button → Bereitschaft → the previous Programmschalter, then cleanup.
6. Reboot test with `al_active` set: cleanup runs on boot.

## Antilegionellen state on the dashboard (maintainer, 2026-11-22: yes)

Today a disinfection shows as plain "Warmwasserbereitung". Kessel `0x005E` / `0x0053` were `0x0100` exactly during the
run of 2026-11-22 (18:36:04-19:26:00); no ordinary hot water run is captured with them, so the flag is unconfirmed.
- **Step 1 (same flash as the schedule):** passive debug sensors by address in `yaml/ttf07_wpm3i_debug.yaml`
  (`DEBUG_KESSEL_005E`, `DEBUG_KESSEL_0053`, target "Kessel", listen only; no writes).
- **Step 2:** compare them in the next ordinary hot water run (daily Eco charge or Programmschalter "Warmwasser").
  `0x005E` = 0 there confirms it.
- **Step 3:** a binary sensor "Antilegionellen Lauf" from `0x005E` (property in `property.h`, entity in
  `yaml/ttf07_wpm3i.yaml`, German name, registers page in one change); then drop the two debug sensors.
- The "Antilegionellen Status" text (Geplant / Startet / Läuft / Beendet) covers ESP-started runs from the first flash.

Dashboard places (`lovelace.dashboard_warmepumpe`, then re-export the example with `export_dashboard.py`):
- **Einstellungen > Warmwasser** (locked entities card): "Antilegionellen Start" (date/time picker), the buttons
  "jetzt starten" and "abbrechen", the setting "Antilegionellenbehandlung", "letzter Lauf".
- **Übersicht > Betrieb jetzt**: "Antilegionellen Status" and, once confirmed, "Antilegionellen Lauf" next to
  Warmwasser and Heizen.
- **Diagnose > Reverse Engineering**: the two debug sensors until step 3.
<!-- SECTION:PLAN:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- **2026-11-22 20:45:** plan approved; nothing implemented yet. **Next:** implement the entities and script in
  `yaml/ttf07_wpm3i.yaml`, gate, ask for the write approval and the flash.
- **2026-11-22 20:46:** the maintainer approved the automatic writes ("ok do it") and wants the state on the
  dashboard. Implemented in `yaml/ttf07_wpm3i.yaml` ("Antilegionellen" block: datetime "Antilegionellen Start", buttons
  "jetzt starten" / "abbrechen", status and last-run texts, a 10 s state machine with scripts `al_start`, globals
  `al_finish` / `al_abort`) and the debug sensors for `0x005E` / `0x0053`; user guide and writes page updated. Differences
  from the design below: no separate boot cleanup (the phase is restored and the state machine resumes); an abort restores
  the earlier Programmschalter after 60 s unless it was Bereitschaft/Unbekannt; the earlier setting `0x0101` is restored
  at the end (not forced to AUS). **Next:** flash with the maintainer's go, dry run (start 2 min ahead), abort test,
  dashboard cards, compare `0x005E` in an ordinary hot water run.
- **2026-11-22 21:03:** first dry run (button pressed by mistake 1 s after setting the picker, so it started at 20:54:59
  instead of 21:30): the abort (button, phase 1) worked: Programmschalter Bereitschaft 20:56:25, Eco again, clock set,
  result "Abgebrochen". Found: the final write `0x0101` = 0 was ignored by the Kessel (sent 0.4 s after the 6 clock
  writes), the setting stayed EIN until set again by hand. Fixed in firmware: the picker only holds the time, the
  button "Antilegionellen planen" commits it (status "Geplant ..." at once, refuses past/invalid times), the setting is
  written 5 s after the clock, read back and retried up to 3 times. Flashed 21:00:54. The dashboard card has "planen",
  a confirmation on "Sofort starten"; "Leistung NHZ" is under Energie > Leistung jetzt. **Next:** the planned run
  (maintainer, 21:30), abort test during a real run, `0x005E` in an ordinary hot water run.
- **2026-11-22 21:54:** planned run 21:30. Start writes OK (`0x0101` read back EIN, clock 00:58), panel 01:00 at
  21:32:09, `0x005E` = 256 from 21:32:14. The compressor lock-out (stopped 20:38:09 by the dry run) ran until 21:38:00;
  the NHZ flow rose 21:39:53, Warmwasserbereitung on 21:40:23, so the ESP's 10 min start check (until 21:40:08) failed
  by 15 s: "Fehler: Start nicht erkannt", clock synced and `0x0101` back to AUS at 21:40. The run went on anyway (so a
  clock sync after 01:00 does not stop it): compressor 21:40:54-21:45:24, NHZ 1/3/7 from 21:45:24/21:47:24/21:49:25,
  flow 69.9 °C, `0x005E` = 0 at 21:53:10, Warmwasserbereitung off 21:53:25 (13 min; the tank was already 54 °C),
  Energie NHZ 0.868 kWh. **T-024 confirmed** against the grid meter (import above the 0.61 kW base, compressor off):
  relay 1 = phase A, +3.6 kW; 3 = A+B, +6.6 kW; 7 = A+B+C, +8.8 kW (nominal 2.9 / 5.9 / 8.8; the rest is pumps); the integrated energy matches the stage times. Fix:
  phase 1 waits while "Verdichter Reststillstand" > 0 (status "Startet (Verdichter Sperrzeit N min)", max 90 min), the
  10 min start check counts from its end. Flashed 21:54:35. **Next:** a new planned run, checked from the HA history.
<!-- SECTION:NOTES:END -->

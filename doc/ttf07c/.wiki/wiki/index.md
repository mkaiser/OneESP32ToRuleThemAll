# TTF07 C wiki index

Knowledge base for the Tecalor TTF07 C (WPM3i). Schema: [`../AGENTS.md`](../AGENTS.md).
Sources: [`../raw/`](../raw/). Menu tree of the control panel: [control panel](../../control-panel.md).

## Registers and CAN bus

- [TTF07 C registers](ttf07c-registers.md) — **All CAN registers in one table (source of truth):** address, property, type, node, HA entity, confirmation status
- [CAN bus](can-bus.md) — Nodes and CAN IDs (`0x100` control panel, `0x601`, `0x680`), message types incl. system messages, frame forms, ID bytes, clock, how to observe and trigger reads
- [Betriebsstatus](betriebsstatus.md) — Bit layout of the WPM3i status word `0x4e5e`, observed values, NHZ stages and power (type plate, grid meter, relay mask `0xFE1E`)
- [Errors](errors.md) — Current error number `0x1388`, the error list `0x0B9A`–`0x0BA3`, error codes seen

## Heating and cooling

- [Heating control](heating-control.md) — Modes (FEK installiert / Wärmepumpe / FEK Emulation), FEK detection, heating curve, what the emulation sends, pump cycles, Eco, Antilegionellen runs (start 01:00, end at NHZ flow 70 °C)
- [FEK2](fek2.md) — Room unit: registration model, it **is** HK1 and sets the flow setpoint, protocol, emulation
- [Cooling](cooling.md) — What is known about cooling addresses (mostly `0x8000`), constraints
- [Writes](writes.md) — Every write the firmware makes to the heat pump and who approved it; one-off writes on request

## Device

- [Device: heatpump-ttf07c](device-heatpump-ttf07c.md) — Hardware, network, configuration, HA entities and Energy dashboard
- [Screenshots](screenshots.md) — How the dashboard and device page screenshots in `doc/ttf07c/images/` are made and retaken

## Sources

- [HA history observations (2026-11-15)](sources/2026-11-15-ha-history-observations.md) — Home Assistant history around the first flash of the ported firmware: Raumeinfluss switching between 2 (FEK attached) and 10 (FEK removed), the compressor stopping normally after the flash, which values changed with the FEK removed and the compressor off, unchanged energy totals, and three short API disconnects (no reboot).
- [Heating curve fit (2026-11-15)](sources/2026-11-15-heating-curve-fit.md) — A fit of the HK1 flow setpoint (`0x0004`) against outdoor temperature and the room setpoint over one week of HA history, with the real FEK unplugged, checked against the real FEK's setpoint after plug-in.
- [Notes of the old TTF07 yaml](sources/2026-11-15-old-ttf07-yaml-notes.md) — The header comments of the old fork's `yaml/ttf07.yaml`: the FEK2 has to be detached because it takes over HK1, the external heating circuit pump's constant power, and how the energy sensors go into the HA Energy dashboard.
- [0x601 configuration block and 0x0052](sources/2026-11-16-0x601-config-block-and-0x0052.md) — Writes from `0x601` to HK1 (`0x301`) recorded over two hours, grouped per minute, compared with the compressor and heating-mode history: the configuration block the manager repeats about every 7 min and how `0x0052` follows the compressor.
- [TBD values against known values (2026-11-16)](sources/2026-11-16-tbd-history-analysis.md) — Seven days of HA history of the then unidentified `TBD_*` sensors, correlated on a 1-min grid with the known sensors and listed at each change with pump and compressor state.
- [Expert menus: CAN traffic (2026-11-17)](sources/2026-11-17-expert-menus.md) — The control panel's expert menus (code 1000) page by page, with the panel's reads on the bus matched to what each page shows; passive capture, the ESP wrote nothing.
- [Expert settings: CAN traffic (2026-11-17)](sources/2026-11-17-expert-settings.md) — The Einstellungen menus browsed page by page, with several settings changed on purpose and set back; the panel's reads and writes matched live.
- [Expert code on the control panel (2026-11-17)](sources/2026-11-17-fachmann-code.md) — The bus traffic while the expert code is entered on the control panel and the first expert menus are opened; passive capture.
- [Control panel error list (2026-11-17)](sources/2026-11-17-fehlerliste-panel.md) — The panel's Diagnose > Fehlerliste, 20 entries transcribed from photos, newest first.
- [FEK2 menus (2026-11-17)](sources/2026-11-17-fek2-menus.md) — The real FEK2's settings and info pages, transcribed from photos while it was registered.
- [TBD_TEMP_03 and the constant TBD values (2026-11-17)](sources/2026-11-17-tbd-temp-03-and-constants.md) — 40 h of HA history of the whole device and three room thermometers, to identify `TBD_TEMP_03` (`0xfe09`, MFG) and the TBD values that never change.
- [Energy counters around midnight (2026-12-04)](sources/2026-12-04-energy-counters-midnight.md) — Three days of HA history of the electrical energy totals (SUM) and day counters (TAG), and an ESP log of the TAG registers, to see how the controller books a day's energy.
- [Energy totals after the EnergyTotal flash (2026-12-04 – 2026-12-06)](sources/2026-12-06-energy-totals-after-flash.md) — Two days and two midnights of HA history and daily statistics of the energy totals after `EnergyTotal` went live: the live check of T-035 (Daily energy lag).

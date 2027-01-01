# Upstream PR texts (fork only)

Ready to paste. Open from `mkaiser:ttf07-port` against `kr0ner:master`. Order: PR 1 → PR 2a (independent) → PR 2b; PR 0b any time.

---

## PR 0b

**Title:** Publish COP once both energy values are in

`wp_cop` used `median` without options, which publishes only every fifth value, so a daily COP could be days old. Input
and output energy also arrive one after the other, so a result could mix a new value with an old one.

Now: `debounce: 5s`, one result after both values are in. The 1–10 range filter stays, no entity changes. Affects all
models that use `wp_cop`.

**Tested** on a TTF07 C with WPM3i: daily heating COP equals heat ÷ electricity, published 5 s after the readings.

---

## PR 1

**Title:** Shared improvements for the TTF07 C with WPM3i (logging, templates, preset climate)

Groundwork for TTF07 C (cool) with WPM3i support (PR 2b). No device-specific code; defaults keep today's behaviour.

**Commits**
- **Add detailed CAN message logging** – sender, addressed node, message type, raw bytes per frame; `sendData` logged.
  ⚠️ "Message received" moves INFO → DEBUG; dropped requests at VERBOSE.
- **Add CanNode Bedienteil and apply control panel writes at once** – panel writes (e.g. `0x100`) update the
  addressed node's entity immediately. Only active if a device file sets the node; `core.yaml` doesn't.
- **Analytics: publish under the entity id** – templates register the id as analytics name. Same as today for all
  device files; lets a device rename entities (`!extend`) and still publish under the common names.
- **Templates: number mode and write lock, device class for wp_generic_combined** – optional:
  - `wp_number` `mode` (auto/slider/box)
  - `wp_number` `write_lock` (C++ expression; refuses writes, reads back)
  - `wp_generic_combined` `device_class` (e.g. energy)
- **Templates: add wp_power and wp_debug**
  - `wp_power`: current × voltage, recalculated on input change
  - `wp_debug`: diagnostic sensor by raw address (no `property.h` entry), optional `type`; listen-only by default
- **wp_climate: add preset thermostat type** – `type: preset`: thermostat from existing entities (Komfort/Eco
  numbers, preset select, current temp/humidity sensors, action binary sensor). Optional setpoint sensor,
  alternative select/numbers, `writable` lambda. `heating`/`hot_water` unchanged.
- **txx_base: configurable VORLAUFISTTEMP target and HK1 settings write lock** – substitutions
  `vorlaufisttemp_target` (default `HK1`), `hk1_settings_write_lock` (default `false`).

**Tested**
- `esp32-poe-technik.yaml` + `thz504.yaml` (CI target): compiles (commits 1–7 on `ae1d414`).
- Whole series on a TTF07 C with WPM3i, running since 2026-11.

---

## PR 2a

**Title:** Introduce ttf07_base.yaml as the shared base for TTF07 variants

Same pattern as `wxx_base.yaml` (b7a9c1a). Prepares a second TTF07 variant (TTF07 C with WPM3i, PR 2b).
Independent of PR 1.

**Changes**
- `ttf07_base.yaml`: `txx_base.yaml` + what every TTF07 has (status binary sensors, temperatures, pressures,
  `EINPHASIGER_BETRIEB`).
- `ttf07.yaml`: variant on it; keeps Kessel status decoding (`0x0a20`), pump power, `VERDICHTER_STILLSTAND`,
  `REGLERDYNAMIK`, `KUEHLEN_EINGESCHALTET`, Programmschalter.
- New substitution `druck_kaeltekreis_scaler` (default `1.0`).
- README hierarchy: `txx_base → ttf07_base → ttf07`.

**No change for `ttf07.yaml` users**
- `esphome config` before/after: same 61 entities (name, domain, unit, state class, device class, icon, interval).
- Only difference: boot lambdas split over two files.
- `esp32-poe-technik.yaml` + `ttf07.yaml`: compiles, cherry-picked alone onto `ae1d414`.

---

## PR 2b

Not before PR 1 is merged. Base: `doc/ttf07c.md`. Ask first whether a `doc/` folder is wanted (else drop commit 12,
upload screenshots into the PR).

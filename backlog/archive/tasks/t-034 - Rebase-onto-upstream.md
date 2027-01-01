---
id: T-034
title: "Rebase onto upstream"
status: Ready
assignee: []
created_date: '2026-12-02 12:00'
labels: [firmware, agent-live, upstream]
milestone: m-0
dependencies: []
ordinal: 500
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Rebase `ttf07-port` onto the new commits of `upstream/master`, compile and flash-test.

Upstream moved (seen 2026-12-02): `eb9b5a2` README, `c0c4723` LGPL-3.0 license with COPYRIGHT notice, `be9917a` `temperature_delta` for temperature differences (#405, #407: may touch templates the fork changed), `1955b0d` README WPL-A hierarchy and Grafana link, `5495321` THZ 5.5 eco EXV/superheat sensors, `e947c42` README links, `4c7bac5` SOL variants, `ded38d1` THZ 5.5 eco settings. Procedure: `dev/development.md` (*Update from upstream*: `git rebase upstream/master`, compile, flash-test); the plan of the series: [Upstream series](<../docs/doc-001 - Upstream-series.md>). The flash needs the maintainer's go; the rebased stack is force-pushed (`--force-with-lease`) only when the maintainer asks. Comes before T-002 (Upstream series review): the review should see the rebased series.
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2026-12-03: fold the commit `fixup! Add TTF07 C knowledge base` (wiki links) into commit 12b when rebuilding the stack.
- 2026-12-03: stack squashed (fixups into 12b, the fork-only docs commits into one) and rebased onto `upstream/master` (13 new commits; no conflicts); backup branch `backup/ttf07-port-2026-12-03`. Upstream's text `FEHLERMELDUNG` broke the names package: taken as text with 0 = "OK" (new first commit, shared code), the Antilegionellen guard now on `0x1388` (maintainer's decision and approval). Gate green (config + compile). Left: flash (maintainer's go), then check the new text entity and the Antilegionellen status; the dashboard still shows the old `sensor.warmepumpe_fehlermeldung` (T-012 (Dashboard after changes)); force-push when asked. Upstream targets (`thz504`, `ttf07`, `wpl25`) not compiled yet (T-002 (Upstream series review)).
- 2026-12-31 07:45 CET: rebased onto 847b148 (2 new commits: `<bitset>`, strictly rising totals) and squashed to 15 commits on the maintainer's request; backup branch `backup/ttf07-port-2026-12-31`. The new upstream guard would have stopped the energy totals at midnight: fixed in `yaml/ttf07_wpm3i.yaml` (root wiki, firmware history). Compiled, flashed 07:42, 200 entities as before. Next: the first midnight with the new guard (01.01., from 00:20 on: `sensor.heatpump_el_energieaufnahme_heizen` rises again after its hold, "… Tag" restarts from 0). Upstream targets (`thz504`, `ttf07`, `wpl25`) not compiled yet (T-002 (Upstream series review)).
- 2026-12-31 08:04 CET: a03498d force-pushed to `origin/ttf07-port` (lease on 8af511e). Checked after the flash: energy totals as before, emulation active after about 1 min, no error; no compressor run since the flash yet. Next: the midnight check above and one compressor run.
- 2026-12-31 08:35 CET: upstream's other models checked against a03498d (ESPHome 2026.12.3, esp32-c3, esp-idf): `thz504`, `ttf07` and `wpl25` compile; `esphome config` of all 12 models valid, entities identical to `upstream/master` (only an empty `device_class` instead of none on the combined sensors). Left: the midnight check and a compressor run.
- 2026-12-31 15:00 CET: three compressor runs since the flash, no error, totals and day counters rise alike (+2.879 kWh heating). Left: the midnight check. Uncommitted: this file, T-037 (Compressor power), T-038 (Daily COP lag), SUMMARY.md, the TTF07 C wiki's device page.
- 2026-12-31 16:05 CET: the midnight check is scheduled in the session for 00:27, followed by the flash for T-038 (Daily COP lag); not run yet.
- 2027-01-01 00:27 CET: midnight check, first part: no total fell, all day counters restarted from 0, the heat total for heating rose at 00:13; the electricity total for
  heating still at its 23:04 value (13.643419 MWh), probably still held (two nights ago it moved at 01:04). Next: read again after 01:04 (session job waiting; by hand
  `python3 /tmp/fwcmp/mid.py`). It must rise before the flash.
- 2027-01-01 01:05 CET: midnight check passed: the electricity total for heating went on at 00:28 by exactly the new day counter (+0.176 kWh), heat at 00:13, nothing fell or was lost.
  Hot water not exercised (no run yet in the new year). Done but for the commit (maintainer's OK), then archive.
- 2027-01-01 13:00 CET: done, archived. The hot water totals have had no run in the new year yet: looked at with T-038 (Daily COP lag).
<!-- SECTION:NOTES:END -->

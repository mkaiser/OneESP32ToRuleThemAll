# Code review: units and checklist

Project data of the skill copier-agent-workflow-review-code (recurring task T-029 (Code review)). One unit per
session, the oldest *Last executed* first. "Code" here is what this fork adds or changes on top of upstream
(`git diff upstream/master -- <unit>`); upstream's own code is reviewed only where the fork touches it.

## Units

| # | Unit | Files | Last executed |
|---|---|---|---|
| 1 | C++ core | `components/wp_core/` (`property.h`, communication, CAN nodes, util) | never |
| 2 | Climates | `components/wp_climate/` | never |
| 3 | Shared yaml | `yaml/core.yaml`, `yaml/templates/`, `yaml/txx_base.yaml`, `yaml/ttf07_base.yaml`, `yaml/ttf07.yaml` | never |
| 4 | TTF07 C device file | `yaml/ttf07_wpm3i.yaml`, `yaml/ttf07_wpm3i_debug.yaml`, `yaml/names/ttf07_wpm3i_de.yaml` | never |
| 5 | Fork tools | `.claude/tools/` (can-capture, config-compare, dashboard), `dev/gate.sh` | never |

A new component or package joins the unit of its layer, or gets one.

## Checklist (every file)
- Shared code stays upstream compatible: new parameters default to the old behaviour; TTF07 C specifics in
  `TTF_07_C` sections and `yaml/ttf07_wpm3i.yaml` (AGENTS.md *The rules*).
- `property.h`: lowercase hex addresses; no unidentified register named (those are `wp_debug` sensors by address).
- Entity names unchanged (HA history is keyed by them); no scale change of a `total_increasing` sensor.
- Every automatic write to the heat pump has its approved row in `doc/ttf07c/.wiki/wiki/writes.md`.
- Upstream style: `git clang-format` on changed lines; no wiki/task references, dates or "maintainer" in code and
  yaml comments.
- `REMOVE-WHEN(T-###)` markers whose task is archived: remove the code (check.py fails on them).

## Traps
- A fix goes into its topic commit of the stack (`dev/development.md` *Commits*), not on top.
- The gate compiles (~10 min); a yaml refactor also needs `.claude/tools/config-compare/` to prove no entity changes.
- Flashing reboots the ESP and HK1 stays reserved up to ~8 min: only with the maintainer's go.

# Doc review: units and rules

Project data of the skill copier-agent-workflow-doc-round (recurring task T-030 (Doc round)). One unit per session,
the oldest *Last executed* first. The code, `property.h` and the live device are the source of truth.

## Units

| # | Unit | Docs | Checked against | Last executed |
|---|---|---|---|---|
| 1 | User guide | `doc/ttf07c.md`, `doc/ttf07c/README.md`, the dashboard example and images | `yaml/ttf07_wpm3i.yaml`, the live dashboard | never |
| 2 | Registers and bus | `doc/ttf07c/.wiki/wiki/ttf07c-registers.md`, `can-bus.md`, `errors.md`, `writes.md` | `components/wp_core/property.h`, `yaml/ttf07_wpm3i*.yaml` | never |
| 3 | Heat pump behaviour | `doc/ttf07c/.wiki/wiki/heating-control.md`, `fek2.md`, `betriebsstatus.md`, `cooling.md`, `device-heatpump-ttf07c.md`, `screenshots.md`; `doc/ttf07c/control-panel.md` | the device file, the HA history | never |
| 4 | Root wiki | `.wiki/wiki/entity-names.md`, `firmware-history.md`, index and log | the code, git | never |
| 5 | Agent instructions | `AGENTS.md`, `dev/development.md`, `backlog/recurring/*.md`, `backlog/docs/`, `upstream/issue-text.md`, both wikis' `AGENTS.md` | the repo layout, the tools, the commit stack | never |

A new page joins the unit of its topic, or gets one.

## Rules
- Current state only (AGENTS.workflow.md *Docs*); history: git and the root `.wiki/wiki/log.md` (the TTF07 C wiki
  keeps no log).
- `doc/ttf07c.md` and `doc/ttf07c/` go upstream: no links out of `doc/ttf07c/`, no wiki/task references in the guide.
- Times in CET; facts carry their source (a `sources/` page, a raw capture or a date).

## Traps
- Never hand-edit the dashboard example or `doc/ttf07c/images/` (AGENTS.md *Do not hand-edit*): regenerate them.
- Never edit `raw/`: a new measurement is a new raw file.
- `AGENTS.workflow.md` is upstream: a fix goes to copier-agent-workflow, not here.

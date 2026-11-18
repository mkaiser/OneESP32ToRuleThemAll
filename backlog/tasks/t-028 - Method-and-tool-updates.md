---
id: T-028
title: "Method and tool updates"
status: Recurring
assignee: []
created_date: '2026-12-02 12:00'
due_date: '2027-01-04'
labels: [docs, agent, recurring]
milestone: m-5
dependencies: []
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Run the skill copier-agent-workflow-update: a newer copier-agent-workflow tag, then the tools `setup.sh` installs (they run here, changelogs since the versions noted below).

Trigger: monthly (`due_date`), and when a template tag is out or `setup.sh` installed a new release.
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2026-12-02: template v0.5.4 -> v0.9.0 (copier update; manual steps: `Recurring` in `statuses`, `nested_copies: []`). Tools: uv 0.13.12, gh 2.106.0, copier 9.19.1, Backlog.md 1.57.4 (does not run here: glibc binary on musl; doctor skipped), llmwiki v1.1.0, Claude Code 2.1.334. Changelogs not reviewed this run (baseline set). Seeded files: none (`git grep '^Seed: '`).
- 2026-12-02: template bug found (report to copier-agent-workflow): `backlog/tools/check.py` `check_refs` reads the docs with `glob('**')`, which skips dot folders (`doc/ttf07c/.wiki/`), while `--staged` reads them from the index: the worktree check passes and the precommit fails on the same old `T###` reference. Fix upstream: `glob(..., include_hidden=True)` (Python 3.11+) or `os.walk`.
- 2026-12-03: template v0.9.0 -> v0.16.2 (copier update; no conflicts). Manual steps: gate runs `precommit.sh --all`; `requires:` kinds, `statuses` with the waiting columns, Blocker tasks T-001 (Register decoding), T-003 (Cooling as FEK), T-004 (Cooling status bits), T-005 (Cooling hours register) to Future (by hand: the CLI does not run here); `remove_when_forms: []`; `review-code.md` marker `REMOVE-WHEN`; guard registered in `.claude/settings.json`. `.gitattributes`: `components/wp_core/type.cpp` stays CRLF (upstream file; `text=auto` leaves CRLF blobs alone). Tools: uv 0.13.12, gh 2.106.0, copier 9.19.1, Backlog.md 1.57.4 (still does not run: glibc binary on musl), llmwiki v1.1.0 (`llmwiki-mcp`), Claude Code 2.1.334 -> 2.1.336 (patch; changelog not reviewed). Seeded files: none. The `check_refs` dot-folder bug is still in upstream v0.16.2: report it there.
- 2026-12-03: template fixes written as v0.16.3 (patch handed to the maintainer; this host has no GitHub credentials): the reference check reads dot folders, check.py fails duplicate and reused task ids, backlog/AGENTS.md has the rule for hosts where the CLI does not run, the update skill chains its worktree steps. After the push and tag: `copier update` to v0.16.3 here.
- 2026-12-04: template v0.16.2 -> v0.16.3 (copier update; no conflicts, no manual steps). Tools: gh 2.106.0 -> 2.106.1 (patch), the rest unchanged since 2026-12-03; Backlog.md still does not run here.
<!-- SECTION:NOTES:END -->

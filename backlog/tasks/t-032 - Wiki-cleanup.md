---
id: T-032
title: "Wiki cleanup"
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
Run the skill copier-agent-workflow-wiki-cleanup on both wikis (`.wiki/` and `doc/ttf07c/.wiki/`): lint, orphans, broken links, stale claims.

Trigger: monthly (`due_date`).
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2026-12-03: both wikis. Every link and named repo path resolves on disk; the registers page covers every property and debug address the TTF07 C yaml uses. Fixed: `writes.md` and `screenshots.md` had no inbound link from another page (commit `fixup! Add TTF07 C knowledge base`, folded by T-034 (Rebase onto upstream)). llmwiki's `wiki_lint` stays red on format only: it parses only a list index (`- [Title](path) — summary` under `##`), requires `type`/`title` frontmatter, and counts every link out of `wiki/` (raw sources, the other wiki, repo docs) as broken; root 11 errors, TTF07 C 36. Open: adopt llmwiki's index and frontmatter format, or keep the tables (the maintainer's call).
- 2026-12-03: the maintainer chose llmwiki's format; both wikis converted (list index, frontmatter, `wiki/sources/` summaries, no links out of a wiki): `wiki_lint` clean. The TTF07 C wiki has no MCP server: lint it through llmwiki's library (`lintWiki` in `~/.local/share/llmwiki/packages/core/dist/lint.js`).
<!-- SECTION:NOTES:END -->

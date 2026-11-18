---
id: T-006
title: "Panel menu registers"
status: Hands
assignee: []
created_date: '2026-12-02 12:00'
labels:
  - heatpump
  - agent-live
milestone: m-4
dependencies: []
requires:
  - "hands: the maintainer at the panel; left open on purpose (2026-11-17)"
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Decode the registers read only in the panel menus with a guided `/test-sensor` pass.

Decode the registers read only in the panel menus (`0x068E`, `0x0074`, `0x0294`, `0x06AE`, `0x4E68`,
`0x4E5A`) with a guided `/test-sensor` pass through the other Einstellungen
menus ([control panel](../../doc/ttf07c/control-panel.md), [registers](../../doc/ttf07c/.wiki/wiki/ttf07c-registers.md)). Requires: the
maintainer at the panel; left open on purpose (2026-11-17).
<!-- SECTION:DESCRIPTION:END -->

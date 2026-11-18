---
id: T-005
title: "Cooling hours register"
status: Event
assignee: []
created_date: '2026-12-02 12:00'
labels:
  - cooling
  - agent-live
milestone: m-4
dependencies: []
requires:
  - "event: the cooling season"
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Confirm "Betriebsstunden Kuehlen" (`0x07ff`).

Confirm "Betriebsstunden Kuehlen" (`0x07ff`), which returns `0x8000` until there are cooling hours
([registers](../../doc/ttf07c/.wiki/wiki/ttf07c-registers.md)). Unblocked by: the cooling season.
<!-- SECTION:DESCRIPTION:END -->

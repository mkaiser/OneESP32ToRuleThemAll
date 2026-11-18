---
id: T-012
title: "Dashboard after changes"
status: Recurring
assignee: []
created_date: '2026-12-02 12:00'
labels:
  - home-assistant
  - agent-live
  - recurring
milestone: m-5
dependencies: []
requires:
  - "event: a change that adds, renames or removes entities"
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
After entity changes, update the HA dashboard, its export and the screenshots.

Recurrent check: after entity changes, update the HA dashboard, its export
(`doc/ttf07c/dashboard-example/`) and the screenshots ([development](../../dev/development.md), "Dashboard and screenshots").

Trigger: a change that adds, renames or removes entities (`requires:`).
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2026-12-06 22:00: run after the Fehlermeldung text sensor (new entity `sensor.hwr_warmepumpe_fehlermeldung`): the live dashboard's "Gerät" card pointed to the gone `sensor.heatpump_fehlermeldung` (fixed through `lovelace/config/save`). Re-exported the example: it now has the Antilegionellen cards and "Leistung NHZ" it lacked; `export_dashboard.py` takes the entity domains from the registry (it missed `datetime`). Screenshots not retaken: next run.
<!-- SECTION:NOTES:END -->

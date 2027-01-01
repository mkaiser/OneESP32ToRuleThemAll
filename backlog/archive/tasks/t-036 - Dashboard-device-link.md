---
id: T-036
title: "Dashboard device link"
status: Ready
assignee: []
created_date: '2026-12-06 22:00'
labels: [home-assistant, agent-live]
milestone: m-0
dependencies: []
ordinal: 3000
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Give the Wärmepumpe dashboard a link to the heat pump's ESPHome device page, so its settings, logs and entities are one tap away.

Maintainer's draft (2026-12-02): "Dashboard: add link to device (ESPhome)". The live dashboard
(`lovelace.dashboard_warmepumpe`, house config) has no link yet. The device page is `/config/devices/device/<device_id>`
(the heat pump's ESPHome device, "Wärmepumpe"); a card on the "Diagnose" view's "Gerät" section, e.g. a button or
tile with `tap_action: navigate`. The example export (`doc/ttf07c/dashboard-example/`) is for other installations
with another device id: there the link needs a form that works without the id (or a comment saying what to put in).
Then the export and screenshots per T-012 (Dashboard after changes).
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2027-01-01 13:00 CET: button "Geräteseite (ESPHome)" in the section "Gerät" of the view Diagnose, live (backup in the house's `backups/2027-01-01-dashboard-warmepumpe.json`); the example dashboard re-exported, its link goes to the ESPHome integration page (no device id). Screenshots: with T-027 (Dashboard screenshots).
<!-- SECTION:NOTES:END -->

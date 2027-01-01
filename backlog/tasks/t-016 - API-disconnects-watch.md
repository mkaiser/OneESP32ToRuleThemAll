---
id: T-016
title: "API disconnects watch"
status: Recurring
assignee: []
created_date: '2026-12-02 12:00'
due_date: '2027-01-04'
labels:
  - firmware
  - agent-live
  - observability
  - recurring
milestone: m-5
dependencies: []
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Watch the short API disconnects, WiFi and the `safe_mode took a long time` warning.

Recurrent check: short API disconnects (1–2 s "unavailable" without reboot, 2026-11-15); watch WiFi and the
`safe_mode took a long time` warning.

Trigger: monthly (`due_date`; the old list gave no interval).
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2027-01-01: the ESP restarted by itself at 13:38:10 CET (values `unknown`, emulation check until 13:44, same firmware of 2026-12-31 16:01), cause unknown: the only one since
  2026-12-23 that no flash explains, 12.5 h after the flash of 01:06. No reset reason is recorded. If it happens again: add ESPHome's `debug` component (reset reason, uptime) to the device file.
<!-- SECTION:NOTES:END -->

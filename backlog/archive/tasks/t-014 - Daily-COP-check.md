---
id: T-014
title: "Daily COP check"
status: Recurring
assignee: []
created_date: '2026-12-02 12:00'
due_date: '2027-01-04'
labels:
  - energy
  - agent-live
  - recurring
milestone: m-5
dependencies: []
---

## Description

<!-- SECTION:DESCRIPTION:BEGIN -->
Check that the daily COP still equals the day's heat divided by its electricity.

The template (`yaml/templates/wp_cop.yaml`) clamps to 1–10 and publishes 5 s after the last of the two energy readings; compare some values with the recorder.

Trigger: monthly (`due_date`; the old list gave no interval).
<!-- SECTION:DESCRIPTION:END -->

## Implementation Notes

<!-- SECTION:NOTES:BEGIN -->
- 2027-01-01: dropped by the maintainer: the filter is fixed and confirmed for heating and hot water (T-038 (Daily COP lag)).
<!-- SECTION:NOTES:END -->

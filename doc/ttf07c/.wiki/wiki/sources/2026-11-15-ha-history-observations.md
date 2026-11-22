---
title: "HA history observations (2026-11-15)"
type: source
tags: [history, fek]
created: 2026-11-15
source_path: ../raw/2026-11-15-ha-history-observations.md
---

# HA history observations (2026-11-15)

Raw note: `raw/2026-11-15-ha-history-observations.md`.

Home Assistant history around the first flash of the ported firmware: Raumeinfluss switching between 2 (FEK attached) and 10 (FEK removed), the compressor stopping normally after the flash, which values changed with the FEK removed and the compressor off, unchanged energy totals, and three short API disconnects (no reboot).

Key facts:
- Raumeinfluss is 2 with the real FEK attached and 10 without it.
- Energy and operating-hour totals survived the port unchanged.
- Short API disconnects of 1–2 s are not reboots.

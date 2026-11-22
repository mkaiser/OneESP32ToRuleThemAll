---
title: "Heating curve fit (2026-11-15)"
type: source
tags: [heating]
created: 2026-11-15
source_path: ../raw/2026-11-15-heating-curve-fit.md
---

# Heating curve fit (2026-11-15)

Raw note: `raw/2026-11-15-heating-curve-fit.md`.

A fit of the HK1 flow setpoint (`0x0004`) against outdoor temperature and the room setpoint over one week of HA history, with the real FEK unplugged, checked against the real FEK's setpoint after plug-in.

Key facts:
- Model: flow − room setpoint = S · (room setpoint − outdoor) + b, with instantaneous outdoor temperature: S = 0.243, b = 0.46, rms 0.05 K.
- With the FEK's own settings (Steigung 0.24) the model predicts its sent setpoint to within 0.01 K.

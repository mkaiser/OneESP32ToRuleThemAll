---
title: "Notes of the old TTF07 yaml"
type: source
tags: [firmware, fek]
created: 2026-11-15
source_path: ../raw/2026-11-15-old-ttf07-yaml-notes.md
---

# Notes of the old TTF07 yaml

Raw note: `raw/2026-11-15-old-ttf07-yaml-notes.md`.

The header comments of the old fork's `yaml/ttf07.yaml`: the FEK2 has to be detached because it takes over HK1, the external heating circuit pump's constant power, and how the energy sensors go into the HA Energy dashboard.

Key facts:
- With the FEK2 attached, the heat pump stops controlling HK1's setpoints itself.
- Datetime properties target the manager, not the Kessel, on the TTF07.

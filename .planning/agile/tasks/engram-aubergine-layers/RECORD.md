# Task: engram-aubergine-layers

## What shipped

- Raise and Extend follow the Aubergine keycaps: Raise+J is the next tab and Raise+K the next window (Shift reverses), Raise+L and Raise+W are line start and end on macOS, select line and word are on Z and Q, comment is on X. Extend has Eject, mute and volume on B Y O U and the screenshot keys on C I E. The design has no layer lock, so the Gorilla Layers module left this keymap.
- process_record_keymap is one function per behavior.
- Both Aubergine design files carry their own templates (myConfiguration): Yuzu's import reads them, its export leaves them out. Every legend belongs to a template slot; only Delete on Backspace keeps an offset. J, K and R have Material Symbols Sharp icons.
- The review found two bugs, fixed in c118d75: line start/end and next tab left Caps Word on, and line start/end selected after a space in camelCase.
- Checked with 16 cases on QMK's test engine in a scratch copy, a planck/rev7 build, and both files imported in Yuzu's editor. Flashed to the Planck on 2026-12-22; the keys were not tried by hand.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 33f0004b94b010eb72df15dd640a5c3d27e625f1 | feat(planck): Engram Raise gets next tab, next window and line start/end; layers follow the Aubergine keycaps |
| 1 | 3d92c2b46e8a90faeb4d3fd0b4c42a0ca3ac3d64 | refactor(planck): Engram's key handling is one function per behavior |
| 1 | 8642558a7afb8218ef31b1c79367a44374a2b0aa | feat(planck): Engram Aubergine keycap designs for Yuzu, with their own templates |
| 1 | c118d75cd4c8f147cdc7a3c553774ba30934a958 | fix(planck): Engram's line start/end and next tab end Caps Word, and camelCase's Shift stays out |

## Files

### Task 1: engram-aubergine-layers

- **Files:** layouts/ortho_4x12_2u_right/engram/Engram 2.40 Aubergine.json, layouts/ortho_4x12_2u_right/engram/KLP Mods Aubergine.json, layouts/ortho_4x12_2u_right/engram/README.md, layouts/ortho_4x12_2u_right/engram/engram-extend.json, layouts/ortho_4x12_2u_right/engram/engram-extend.png, layouts/ortho_4x12_2u_right/engram/engram-raise.json, layouts/ortho_4x12_2u_right/engram/engram-raise.png, layouts/ortho_4x12_2u_right/engram/keymap.c, layouts/ortho_4x12_2u_right/engram/keymap.json

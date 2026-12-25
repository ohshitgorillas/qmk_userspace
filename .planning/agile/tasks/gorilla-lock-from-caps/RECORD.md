# Task: gorilla-lock-from-caps

## What shipped

- Gorilla Layers' GL_LOCK now locks the layer you are holding, as QMK's Layer Lock does: tapped, it locks the highest layer on if the keymap lets it and it isn't locked, moving the lock off any other layer, and otherwise unlocks. The old flow, GL_LOCK then the next MO() key, is gone.
- Engram's GL_LOCK moved from Extend+K to the Caps key on Lower and Raise, because the owner found Lower too full for a QMK-style lock key and Caps already locks things; the Lower and Raise pictures show "Lock layer" there, and the owner wants no padlock on the Yuzu keycap designs.
- The risk review found that a layer gorilla_held_layer() showed could not stay locked, and that a held MO() key lost its layer when unlocked; both are fixed in the module (9db976b) with host tests.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 93a420a5e755e64d0cad590aea8739ff7032f86d | feat(planck): Engram locks Lower or Raise from Caps, as QMK's Layer Lock does |
| 1 | 62e1bc18d00af31931d2c915d06c6e168ab99225 | docs(planck): Engram's lock moves to Caps on the Lower and Raise pictures |
| 1 | 68da32a969a6c6f836295fe5d2dc3cf406445437 | fix(planck): Engram's modules take the gorilla_layers fix for held and shown layers |

## Files

### Task 1: gorilla-lock-from-caps

- **Files:** layouts/ortho_4x12_2u_right/engram/README.md, layouts/ortho_4x12_2u_right/engram/engram-extend.json, layouts/ortho_4x12_2u_right/engram/engram-extend.png, layouts/ortho_4x12_2u_right/engram/engram-lower.json, layouts/ortho_4x12_2u_right/engram/engram-lower.png, layouts/ortho_4x12_2u_right/engram/engram-raise.json, layouts/ortho_4x12_2u_right/engram/engram-raise.png, layouts/ortho_4x12_2u_right/engram/keymap.c, modules/ohshitgorillas

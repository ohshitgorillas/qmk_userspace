# Task: engram-layer-pictures

## What shipped

- Engram's layer pictures follow keymap.c again.
- The base picture's left thumb keys read Tab, Num, Bksp, Enter (were Tab, Enter, Bksp, Num), and the Num picture's red Num key moved with it.
- The Fn picture shows Repeat on K, for QK_REP in the working tree's keymap.c (not committed yet).
- The Nav picture was already right and is unchanged. The pictures were redrawn from their JSON in keyboard-layout-editor.com; a control redraw of Nav matched the committed file byte for byte.
- Committed on cadence/v0.1.0, not on a fix branch off main: main still has the old layer names, so the Num and Fn files do not exist there.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | a8a9628f698932b8f31a8825c845a1d9e849aa7a | docs(planck): Engram's pictures follow the thumb keys (Num, Backspace, Enter) and show Repeat on Fn |

## Files

### Task 1: engram-layer-pictures

- **Files:** layouts/ortho_4x12_2u_right/engram/engram-base.json, layouts/ortho_4x12_2u_right/engram/engram-base.png, layouts/ortho_4x12_2u_right/engram/engram-fn.json, layouts/ortho_4x12_2u_right/engram/engram-fn.png, layouts/ortho_4x12_2u_right/engram/engram-num.json, layouts/ortho_4x12_2u_right/engram/engram-num.png

# Task: engram-hyper-edit-a

## What shipped

- The earlier task (engram-edit-keys-move) left A empty on both Edit and Func. The owner decided that the one-shot Hyper goes to Edit's A and comes off Edit's M, and that the rest stays as it is for now.
- Edit's left home row is now Cmd, Ctrl, Shift, Opt, Hyper. Edit's M is empty, Func's A stays empty, and Comment stays on P.
- The README's Edit section and the Edit layer picture follow; the PNG was redrawn from its JSON in keyboard-layout-editor.com, after a control redraw of the base picture matched the committed file byte for byte.
- It builds with qmk compile -kb planck/rev7 -km engram, and the build at 3a0733e was flashed to the Planck from the fix branch, at the owner's request, before the review finished. The risk review raised nothing.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 3a0733e7ece978eec2d338d9694f8de681e60e0f | feat(planck): Engram's one-shot Hyper moves from Edit's M to Edit's A |

## Files

### Task 1: engram-hyper-edit-a

- **Files:** layouts/ortho_4x12_2u_right/engram/README.md, layouts/ortho_4x12_2u_right/engram/engram-edit.json, layouts/ortho_4x12_2u_right/engram/engram-edit.png, layouts/ortho_4x12_2u_right/engram/keymap.c

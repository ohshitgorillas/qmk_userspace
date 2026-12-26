# Task: engram-edit-keys-move

## What shipped

- The owner asked for four moves on the Engram Planck keymap's Edit layer: next tab and next window to Q and Z, the app switcher to R, Hyper to M, and Select Line, Select Word, Indent and Outdent to G, X, J and K.
- Edit's Q is now next tab and Z next window (were Select Word and Select Line); R is the app switcher and M the one-shot Hyper (were Outdent and Indent); G, X, J, K are Select Line, Select Word, Indent, Outdent. Edit's A and Func's A, where the switcher and Hyper were, are empty.
- Two readings were mine, not stated by the owner: "hyper to M" was taken as Edit's M, since Func's M is F10; and "in/outdent" was taken in that order, so Indent is on J, left of Outdent on K, the reverse of how they sat on R and M.
- The README's Edit and Func sections and the Edit and Func layer pictures follow the moves; the PNGs were redrawn from their JSON in keyboard-layout-editor.com, after a control redraw of the base picture matched the committed file byte for byte.
- It builds with qmk compile -kb planck/rev7 -km engram. Nothing was flashed. The risk review raised nothing.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 5b7539442bf31ea11fac838efc903c5745148c95 | feat(planck): Engram's Edit moves next tab and window to Q and Z, the app switcher to R, Hyper to M, and select and indent to G, X, J, K |
| 1 | 902644311d3ffc3825d22504820a006566a76467 | docs(planck): Engram's README and the Edit and Func pictures follow the moved keys |

## Files

### Task 1: engram-edit-keys-move

- **Files:** layouts/ortho_4x12_2u_right/engram/README.md, layouts/ortho_4x12_2u_right/engram/engram-edit.json, layouts/ortho_4x12_2u_right/engram/engram-edit.png, layouts/ortho_4x12_2u_right/engram/engram-func.json, layouts/ortho_4x12_2u_right/engram/engram-func.png, layouts/ortho_4x12_2u_right/engram/keymap.c

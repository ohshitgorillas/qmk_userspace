# Task: engram-delete-keys

## What shipped

- Shift takes a whole word and Raise deletes forward: Shift+Backspace deletes the previous word, Raise+Backspace is Delete, Raise+Shift+Backspace deletes the next word (Opt on macOS, Ctrl elsewhere).
- Extend was too far a curl for the common deletes. Extend+Backspace stays a Delete that Shift does not change; the owner decided Extend+Shift+Backspace is Shift+Delete, not a literal Shift+Backspace.
- The review found one bug, fixed in 8462654: a one-shot Shift left by xcase's camelCase went out with the word delete.
- Checked with 12 cases on QMK's test engine in a scratch copy, as a macOS and a non-macOS host, and a planck/rev7 build. Not tried on the board.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | e7e93e42cd31c6d981d23a0610ac070e0952c8b0 | feat(planck): Engram Shift+Backspace deletes a word, and Raise+Backspace is Delete |
| 1 | 846265432a9dc488a9940ff3e74017066b695aae | fix(planck): Engram's word delete drops a pending one-shot Shift |

## Files

### Task 1: engram-delete-keys

- **Files:** layouts/ortho_4x12_2u_right/engram/README.md, layouts/ortho_4x12_2u_right/engram/engram-extend-raise.json, layouts/ortho_4x12_2u_right/engram/engram-extend-raise.png, layouts/ortho_4x12_2u_right/engram/engram-raise.json, layouts/ortho_4x12_2u_right/engram/engram-raise.png, layouts/ortho_4x12_2u_right/engram/keymap.c

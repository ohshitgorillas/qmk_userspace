# Task: engram-thumb-enter-lower-bksp

## What shipped

- Engram's left thumb keys go Enter, Lower, Backspace instead of Lower, Backspace, Enter.
- Lower now sits under the resting thumb and Backspace moves out beside Space, so Enter and Backspace are no longer side by side and a missed Backspace can't send a message.
- Raise's Delete moved with Backspace, so Raise+Backspace is still Delete. The base, Lower and Raise pictures were re-rendered to match.
- It builds with qmk compile -kb planck/rev7 -km engram. The risk review raised nothing.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 2e6b2a12bd5b0632195776521a2d79c6bc6b7ef7 | feat(planck): Engram's left thumb keys go Enter, Lower, Backspace |

## Files

### Task 1: engram-thumb-enter-lower-bksp

- **Files:** layouts/ortho_4x12_2u_right/engram/engram-base.json, layouts/ortho_4x12_2u_right/engram/engram-base.png, layouts/ortho_4x12_2u_right/engram/engram-lower.json, layouts/ortho_4x12_2u_right/engram/engram-lower.png, layouts/ortho_4x12_2u_right/engram/engram-raise.json, layouts/ortho_4x12_2u_right/engram/engram-raise.png, layouts/ortho_4x12_2u_right/engram/keymap.c

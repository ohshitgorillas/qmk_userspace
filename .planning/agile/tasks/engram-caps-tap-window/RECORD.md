# Task: engram-caps-tap-window

## What shipped

- Engram's Caps key waits up to 300 ms between taps instead of QMK's default 200, as the owner asked, so two taps (Caps Message) and three (Caps Lock) are easier to land.
- TAPPING_TERM is set in Engram's config.h. The Caps tap dance is the only key there that uses it, and pressing any other key still ends the wait at once.
- Built; the compiled tap_dance_task compares against 300. Not yet flashed.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 89d7ff8288e8f581d6f24ca40680425005713841 | fix(planck): Engram's Caps key waits 300 ms between taps, not 200 |

## Files

### Task 1: engram-caps-tap-window

- **Files:** layouts/ortho_4x12_2u_right/engram/config.h

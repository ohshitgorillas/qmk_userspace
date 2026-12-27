# Task: engram-dquote-caps-word-leader

## What shipped

- On the Planck's Engram keymap, a tap of `"` ends Caps Word again and goes to a Leader sequence again, so Leader, x, c, " starts xcase with `"` between the words. The owner asked for this on 26 Dec.
- Since `"` became a hold key (rofl) the keymap types its tap, so Caps Word and the Leader never saw it: Caps Word stayed on after it, and in a Leader sequence it was typed and the Leader kept waiting.
- The tap now shares one function, tap_shifted, with `?`, which got this handling when it became a hold key.
- Checked by building planck/rev7:engram, which compiled and linked; nothing was flashed, so it is untested on hardware.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | aa7e6a0d868945b4f399efdc72729e27fcfc84aa | fix(planck): Engram's " ends Caps Word and is a Leader key again |

## Files

### Task 1: engram-dquote-caps-word-leader

- **Files:** layouts/ortho_4x12_2u_right/engram/keymap.c

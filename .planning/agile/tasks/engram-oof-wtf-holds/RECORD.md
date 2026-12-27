# Task: engram-oof-wtf-holds

## What shipped

- On the Planck's Engram keymap, `-` held for 350 ms types "oof" and `?` types "wtf", beside the four keys that already type lmfao, rofl, lmao and lol; the owner chose "wtf" on 26 Dec. Shift held with the hold gives capitals.
- A tap still types the key, now on release, and Shift still gives `_` and `!`. Holding `-` no longer repeats it.
- `?` is LT on `/`, so the keymap types its tap; that tap still ends Caps Word and still goes to a Leader sequence, so Leader, x, c, ? keeps `?` as the xcase delimiter.
- The README and config.h name the two new holds.
- Checked by building planck/rev7:engram, which compiled and linked; nothing was flashed, so the holds are untested on hardware.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 6e71b0dcd97af04c574cf1dfa501f470014be07c | feat(planck): Engram's - and ? held for 350 ms type oof and wtf |

## Files

### Task 1: engram-oof-wtf-holds

- **Files:** layouts/ortho_4x12_2u_right/engram/README.md, layouts/ortho_4x12_2u_right/engram/config.h, layouts/ortho_4x12_2u_right/engram/keymap.c

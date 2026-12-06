# Task: goto-hyper

## What shipped

- Go to app now sends Hyper (Ctrl+Opt+Cmd+Shift) plus the letter, on Apple hosts only, from both FrogEC's Fn+G prefix and the shared tradhhkb Leader single-letter shortcuts (which previously sent a fixed F13-F24 chord per app, on any host). The chord table is gone from the firmware; the app list lives in karabiner_goto_app.json, moved to the tradhhkb layout, with twelve Hyper+letter rules (not installed). Verified by clean builds on QMK 0.34.8 of cipulot/ec_60x:frogec, :tradhhkb, :tradhhkb_frogmini and geonworks/frogmini/fmh:tradhhkb, each EC60X keymap table byte-identical to its build before the change, and a parse of the Karabiner file (12 rules, all four modifiers mandatory). FrogEC flash images recut and checked against the built .bin. Nothing was flashed. Leader letters outside the twelve (Q, F, Z, X, N and others) send a Hyper chord that no rule binds yet.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 1029fb4f615f74cda327de7ea6188174cbc97db4 | feat(tradhhkb): go to app sends Hyper+letter |

## Files

### Task 1: goto-hyper

- **Files:** keyboards/cipulot/ec_60x/keymaps/frogec/keymap.c, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/karabiner_goto_app.json, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c

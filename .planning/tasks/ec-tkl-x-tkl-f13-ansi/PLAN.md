# Task: EC TKL X keymap onto the tkl_f13_ansi community layout

The `tradansi` keymap for the Freebird TKL on its Cipulot EC TKL X sits in
`keyboards/cipulot/ec_tkl_x/keymaps/tradansi/` because upstream `ec_tkl_x`
names no layout with a 6.25U bottom row and declares no community layouts.
QMK already ships the `tkl_f13_ansi` community layout (88 keys, F13 ANSI TKL,
6.25U bottom row), the shape this board is built as. As was done for
`LAYOUT_60_hhkb_true` on `ec_60x` (fork commit `924ccbfd75`), the fork's
`ec_tkl_x` gets that layout and declares it, and the keymap moves to
`layouts/tkl_f13_ansi/tradansi/`. Upstream master has no such change (fork is
0 commits behind).

Wiring, from the previous task's VIA-verified `LAYOUT_all` keymap: the 88
populated positions, in `tkl_f13_ansi` key order; F13 `0,14`, Backspace
`1,14`, `\` `2,13`, Enter `3,13`, LShift `4,0`, RShift `4,13`, Up `4,16`,
bottom row `5,0 5,1 5,2 5,6 5,9 5,11 5,12 5,13 5,14 5,16 5,17`.

## 1. LAYOUT_tkl_f13_ansi on ec_tkl_x (QMK fork)
**Files:** `/Users/atom/qmk/keyboards/cipulot/ec_tkl_x/keyboard.json`
**Action:** Add `LAYOUT_tkl_f13_ansi`, 88 keys, `x`/`y`/`w` taken from `layouts/default/tkl_f13_ansi/info.json` key for key, matrix positions as above. Add `"community_layouts": ["tkl_f13_ansi"]`.
**Verify:** the new layout's keys, stripped of `matrix`, equal the community layout's `info.json` keys in order; its matrix positions are exactly the 88 non-`KC_NO` positions of the current keymap; `qmk lint -kb cipulot/ec_tkl_x` reports no errors.

## 2. Move the keymap
**Files:** `keyboards/cipulot/ec_tkl_x/keymaps/tradansi/*` -> `layouts/tkl_f13_ansi/tradansi/*`
**Action:** `git mv` the four files; switch `keymap.c` to `LAYOUT_tkl_f13_ansi`, drop the 8 `XXXXXXX` fillers and the `LAYOUT_all` comment.
**Verify:** `qmk compile -kb cipulot/ec_tkl_x -km tradansi` builds from `layouts/tkl_f13_ansi/tradansi` (the board-level keymap no longer exists), and the `keymaps` symbol's bytes in the new ELF equal the bytes from the build before the move. Testing scope: the policy's strong area (a wrong matrix position compiles cleanly); byte equality of the table against the pre-move build, which was verified against Cipulot's VIA definition, is the whole check.

## Outcome

- Shipped: `LAYOUT_tkl_f13_ansi` and `"community_layouts": ["tkl_f13_ansi"]` on `ec_tkl_x` in the QMK fork (`29967fb6dc`, local `master`, not pushed); the keymap moved to `layouts/tkl_f13_ansi/tradansi` on `LAYOUT_tkl_f13_ansi` (`c1fc96d`).
- Verified: layout geometry equals the community layout's `info.json` key for key; `qmk lint` passes; the build reads `layouts/tkl_f13_ansi/tradansi` and the ELF's 432-byte `keymaps` table is byte-identical to the pre-move build.
- Deviations: none. `qmk compile` has to run from `~/qmk`; from the userspace the CLI does not find the firmware tree. Nothing flashed.

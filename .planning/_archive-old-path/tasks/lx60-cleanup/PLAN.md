# Task: lx60-cleanup

The shared 60% keymap (`layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas`)
builds the Luminkey LX60 and the Alchemy Al.6 (`cannonkeys/bastion60`). The
owner approved: remove the Tofu60 leftovers (the board is gone), trim
`config.h` to the lines that do something, fold the per-key timing callbacks
and name the layers, and add FrogEC's triple-tap-Esc bootloader key to the
HHKB-style layer. Out of scope: `TD_SELW`, the README's timing and meme
drift, the Neo60 and Zed60 keymap copies.

Baseline before any edit: single-job `qmk compile` of `luminkey/lx60` and
`cannonkeys/bastion60` at `ohshitgorillas`, ELF and image kept in the
scratchpad.

## 1. Tofu60 leftovers

**Files:** `qmk.json`, `keyboards/dztech/tofu60/` (deleted), `layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/{tofu60-2.png (deleted),README.md}`, `.planning/PROJECT.md`; root `dztech_tofu60_*.uf2` (ignored, moved to the Trash)
**Action:** Drop the `dztech/tofu60` build target and the board folder. The README's HHKB-style layer image points at the missing `tofu60-2fn.png`; point it at `osg60fn.png`. PROJECT.md's out-of-scope line names the removed `gtofu` keymap; drop the name. The Planck review's prose about the Tofu60 stays (history).
**Verify:** `git grep -i tofu -- . ':!keyboards/planck' ':!keyboards/neo' ':!keyboards/mechlovin' ':!.planning/tasks'` prints nothing; `qmk.json` parses.

## 2. config.h and keymap.c without behavior change

**Files:** `layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/{config.h,keymap.c}`
**Action:** Remove the `ENABLE_RGB_MATRIX_*` undefs (neither board has an RGB matrix) and each other line whose removal leaves both images unchanged; keep the `RGBLIGHT_EFFECT_*` undefs (the Bastion60 enables four animations). In `keymap.c`: an enum names the five layers, one helper answers "is this a Caps layer-tap", and the three timing callbacks call it; the header names the LX60 and the Al.6.
**Verify:** Both boards build and each `.bin` is byte-identical to its baseline. If LTO reorders code from the callback fold, the `keymaps` table must still be byte-identical and the text size within a few bytes.

## 3. Triple-tap Esc for the bootloader

**Files:** `layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/{keymap.c,README.md}`
**Action:** Copy FrogEC's `TD_BOOT` (`reset_keyboard()` on exactly three taps) onto layer 4's Esc position, which is `XXXXXXX` today; mention it in the README's HHKB-style layer section.
**Verify:** Both boards build; the `keymaps` table differs from the baseline in exactly one entry, layer 4 row 0 column 0, `KC_NO` -> `TD(TD_BOOT)`.

## Outcome

Shipped in `b065d3c` and `7daa78c` (Tofu60 leftovers), `1a7a130` (`config.h`), `79f0fc9` (layer names, timing helper), `7f00d07` (triple-tap Fn+Esc bootloader).
`config.h` went from 80 lines to 24, and both images stayed byte-identical. A positive control showed the four kept `RGBLIGHT_EFFECT_*` undefs save 1188 bytes on the Bastion60.
Deviation: the timing-helper commit is not byte-identical. The `keymaps` tables are identical, and the images grew 56 bytes (LX60) and 64 bytes (Bastion60) because `get_tapping_term` is now inlined into its callers.
The boot key changes exactly one `keymaps` word on each board: layer 4, row 0, column 0, `0x0000` -> `0x5701` (`TD(TD_BOOT)`). Built only, not flashed. The three root Tofu60 `.uf2` files went to the Trash; the four in `~/qmk` were left alone.

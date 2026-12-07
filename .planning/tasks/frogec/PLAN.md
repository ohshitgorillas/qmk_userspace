# Task: FrogEC keymap for the Frog Mini EC

A standalone `cipulot/ec_60x:frogec` keymap for the Frog Mini EC (Cipulot EC60X
SE, 7u HHKB bottom row), replacing `tradhhkb_frogmini`. `tradhhkb` goes back to
being the HHKB's keymap only. The owner's decision: stock QMK features only; a
tap dance callback that says what a double tap does is fine, changing how a
double tap is detected is not.

## 1. HHKB-only tradhhkb

**Files:** `keyboards/cipulot/ec_60x/keymaps/tradhhkb/keymap.c`, `keyboards/cipulot/ec_60x/keymaps/tradhhkb_frogmini/` (deleted), `layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c` (comment)
**Action:** Delete `tradhhkb_frogmini`. Remove `TRADHHKB_BOTTOM_ROW_7U` and the `EC60X_4x` macros from the adapter, wiring 4A = GUI, 4B = Alt, 4C = `KC_NO` directly. Drop the Frog Mini EC mentions from both comments. No behavior change to `tradhhkb`.
**Verify:** `qmk compile -c -kb cipulot/ec_60x -km tradhhkb` exits 0 and the `keymaps` table in the ELF is byte-identical to the one built before the change. Testing stops there: nothing in the HHKB build may change.

## 2. frogec keymap

**Files:** `keyboards/cipulot/ec_60x/keymaps/frogec/{keymap.c,config.h,rules.mk,keymap.json}` (new)
**Action:** Own `LAYOUT_all` layers, leader sequences without the go-to block, caps lock indicator. Changes from the current Frog Mini layout:
- Fn is a tap dance: held, the Fn layer; tapped twice, Compose (`KC_NUBS`)
- Fn+Esc is a tap dance: tapped exactly three times, bootloader
- Fn+Q Leader; Fn+W, Fn+E `SELECT_WORD`, `SELECT_LINE` (getreuer's select_word community module)
- Fn+Z, X, C, V Eject, Mute, Vol Down, Vol Up; Fn+A, S, D, F and the old Fn+Z Leader are gone
**Verify:** `qmk compile -c -kb cipulot/ec_60x -km frogec` exits 0. The `keymaps` table decoded from the ELF differs from the baseline `tradhhkb` table only at: 3E on layer 0 (the Fn tap dance), 4A/4B/4C on both layers (7u bottom row: 4B = GUI, 4C = Alt), and on layer 1 Esc, Q, W, E, A, S, D, F, Z, X, C, V with the keycodes above. Tap dance timing is not testable without the board; the callbacks are checked by reading them against `process_tap_dance.c`.

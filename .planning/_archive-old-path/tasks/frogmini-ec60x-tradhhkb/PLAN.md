# Task: tradhhkb on the Frog Mini EC (Cipulot EC60X SE, 7U HHKB bottom row)

The Frog Mini EC runs stock Cipulot firmware with a VIA-edited keymap, so it has
no caps word, leader, autocorrect or compose on Fn+Q. The existing
`cipulot/ec_60x:tradhhkb` build is wired for the HHKB Pro Classic's 6U bottom
row and would misplace this board's right-hand mods. Give this board its own
`tradhhkb` build.

Wiring, from Cipulot's VIA definition for the options this board is set to
(layout options `0x122`: split backspace, right shift 1.75U | 1U, bottom row
7U HHKB): `0D` = `\`, `0E` = `` ` ``, `1D` = Backspace, `2D` = Enter,
`30` = LShift, `3C` = RShift, `3E` = Fn, `41` = Alt, `42` = GUI, `46` = Space,
`4B` = GUI, `4C` = Alt. Only the right-hand bottom row differs from the HHKB
Pro Classic (`4A` = GUI, `4B` = Alt there).

Owner's decision: no underglow on this board. The strip stays dark except for
the white caps lock indicator, as on the HHKB build.

## 1. Selectable bottom row in the EC60X adapter
**Files:** `keyboards/cipulot/ec_60x/keymaps/tradhhkb/keymap.c`
**Action:** Put the adapter's `4A`, `4B` and `4C` entries behind one switch, `TRADHHKB_BOTTOM_ROW_7U`. Unset keeps today's 6U true-HHKB wiring. Set gives `4A` = `KC_NO`, `4B` = right GUI, `4C` = right Alt.
**Verify:** `qmk compile -c -kb cipulot/ec_60x -km tradhhkb` exits 0, and the `keymaps` table decoded from the new ELF is identical, position for position, to the one decoded from the build made before the change. Testing scope: this is the policy's strong area (a wrong matrix position compiles cleanly), and the before/after table comparison is the check that the HHKB build did not move. Testing stops there.

## 2. Frog Mini EC keymap
**Files:** `keyboards/cipulot/ec_60x/keymaps/tradhhkb_frogmini/{keymap.c,config.h,rules.mk,keymap.json}` (new), `layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c` (header comment only)
**Action:** A thin keymap that sets `TRADHHKB_BOTTOM_ROW_7U` and includes the `tradhhkb` adapter's `keymap.c`, `config.h` and `rules.mk`, so the layers, features and caps lock indicator stay in one place.
**Verify:** `qmk compile -c -kb cipulot/ec_60x -km tradhhkb_frogmini` exits 0. The `keymaps` table decoded from the ELF holds the expected keycode at every position listed above on layers 0 and 1, `KC_NO` on `1E`, `2C`, `31`, `44`, `48` and `4A`, and differs from the HHKB build's table at `4A`, `4B` and `4C` only. The ELF links caps word, leader, autocorrect and VIA, and no mouse keys. Testing scope: same strong area. The expectations come from Cipulot's VIA definition, not from the adapter. Testing stops there.

## 3. Calibration-safe images
**Files:** none tracked (`*.bin` is ignored)
**Action:** Cut the built image into sector 0 (`0x08000000`, 16 KiB) and the code from `0x08008000`, leaving out settings sector 1 (`0x08004000`). No flashing in this task.
**Verify:** sector 0 + the image's own bytes for sector 1 + the app file reproduce the built `.bin` byte for byte.

## Outcome

- Shipped: selectable bottom row in the adapter `abea3d8`, Frog Mini EC keymap `tradhhkb_frogmini` `f63d36f`.
- Verified: clean builds of `cipulot/ec_60x:tradhhkb` and `cipulot/ec_60x:tradhhkb_frogmini`. The HHKB build's decoded `keymaps` table is identical before and after the adapter change. The Frog Mini table matches Cipulot's VIA wiring at all 33 checked positions (0 mismatches) and differs from the HHKB table at `4A`, `4B` and `4C` only. The ELF links caps word, leader, autocorrect (the 11,653-byte custom dictionary), VIA and the caps lock lighting layer, and no mouse keys.
- Images: `ec60x_frogmini_sector0.bin` and `ec60x_frogmini_app.bin` in the repo root (ignored by git). With the image's all-zero sector 1 between them they reproduce the built `.bin` byte for byte.
- Not done: nothing was flashed. The owner flashes after backing up the board's current flash.
- Open risk: the board's saved settings were written by stock firmware. If that firmware's settings format differs from this tree's, the new firmware resets them and the board needs recalibrating once.

# Task: Freebird TKL keymap on its new Cipulot EC TKL X PCB

The Freebird TKL has been converted to EC on a Cipulot EC TKL X PCB (USB name
"EC TKL X", VID 0x6369, PID 0x6BC8; QMK target `cipulot/ec_tkl_x`). The
`tradansi` keymap targets the old `keebsforall/freebirdtkl` PCB, so the board
needs the same keymap built for the new PCB.

Wiring, from Cipulot's VIA definition for `ec_tkl_x` with the options this
board is built as (F13, unified backspace, unified left shift, unified right
shift, ANSI, bottom row 6.25U): 88 keys. F13 = `0,14`, Backspace = `1,14`,
`\` = `2,13`, Enter = `3,13`, LShift = `4,0`, RShift = `4,13`, bottom row
`5,0 5,1 5,2 | 5,6 | 5,9 5,11 5,12 5,13`. Upstream `keyboard.json` names no
layout with a 6.25U bottom row, so the keymap uses `LAYOUT_all` with `KC_NO` at
the 8 positions this board does not populate (`1,13`, `2,14`, `3,12`, `4,1`,
`4,12`, `4,14`, `5,4`, `5,8`).

## 1. EC TKL X keymap
**Files:** `keyboards/cipulot/ec_tkl_x/keymaps/tradansi/{keymap.c,config.h,rules.mk,keymap.json}` (new)
**Action:** The `tradansi` layers, Leader, OS detection and modules, on `LAYOUT_all`. VIA on, because Cipulot's EC calibration menu (`via_ec.c`) only builds with VIA. LTO stays on: upstream `ec_tkl_x` builds with LTO, as do the flashed `frogec` and `hhkb` EC builds.
**Verify:** `qmk compile -c -kb cipulot/ec_tkl_x -km tradansi` exits 0. The `keymaps` table decoded from the ELF holds, at each of the 88 positions the VIA definition populates, the keycode `tradansi` has at that key, and `KC_NO` at every other matrix position, on both layers. The ELF links VIA's EC calibration handler and the leader. Testing scope: the policy's strong area (a wrong matrix position compiles cleanly), and the expectations come from Cipulot's VIA definition, not the keymap. Testing stops there.

## 2. Flash layout
**Files:** none tracked (`*.bin` is ignored)
**Action:** Find where the wear-leveling EEPROM (`backing_size` 8192) sits in flash for this build, and whether the built `.bin` leaves that region blank and starts the app after it.
**Verify:** the wear-leveling base address and size read from the build's config, and the `.bin`'s bytes over that range, are reported. No flashing in this task.

## Outcome

- Shipped: `cipulot/ec_tkl_x:tradansi` in `e19d542`. VIA on, LTO on (the brief said off; upstream `ec_tkl_x` and the flashed `frogec` and `hhkb` builds all use LTO, so the brief's premise did not hold).
- Verified: clean build, 89,820-byte `.bin`. The decoded `keymaps` table matches Cipulot's VIA wiring for F13 / unified backspace, left shift and right shift / ANSI / 6.25U at all 216 positions on both layers (88 populated, 0 mismatches). The check was confirmed to fail on a wrong bottom-row option and on two swapped keys. VIA's EC calibration code is linked (`ec_noise_floor`, `ec_show_calibration_data`).
- Flash layout: the build uses the EFL wear-leveling driver with `WEAR_LEVELING_EFL_FIRST_SECTOR 1` (STM32 DFU on the F411), so settings and calibration live in sector 1, `0x08004000`–`0x08007FFF`, as on the EC60X. The `.bin` holds the vector table in sector 0 (`0x1E0` bytes), all zeros over sector 1, and the app from `0x08008000`, so the EC60X sector-0-plus-app write pattern applies to this board.
- Not done: nothing flashed. The owner calibrated the board in VIA on its stock firmware during this task, so the first flash must also leave sector 1 alone. Whether this firmware accepts the stock firmware's saved settings is still open.

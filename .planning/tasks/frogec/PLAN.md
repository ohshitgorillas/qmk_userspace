# Task: FrogEC, a Frog Mini EC keymap of its own

The Frog Mini EC (Cipulot EC60X SE, 7U HHKB bottom row) gets its own keymap,
`cipulot/ec_60x:frogec`. It starts from `tradhhkb` and adds the owner's
decisions below. The HHKB Pro Classic build (`cipulot/ec_60x:tradhhkb`) and
`tradhhkb_frogmini` keep their behavior.

Owner's decisions for FrogEC:

1. Double-tap Fn sends Compose (`KC_NUBS`): two taps inside the tap window, no
   other key in between, sent on the second release. Fn stays an immediate
   momentary layer key. Fn+Q stays Compose.
2. Fn+W selects the word, Fn+E the line.
3. Bootloader moves to Fn+Esc tapped three times. Fn+Esc alone sends Esc.
4. Mute, Vol Down, Vol Up move to Fn+X, Fn+C, Fn+V.
5. macOS only: Fn + right Shift + A/S/D sends Cmd+Shift+3/4/5.
6. macOS only: Fn+G, then a letter, goes to an app. The firmware sends one
   chord per app and Karabiner-Elements opens the app.

Settled here (technical):

- QMK tap dance carries both the Fn double tap and the Esc triple tap. The tap
  window is 250 ms between presses (`FROGEC_TAP_WINDOW`).
- The go-to letter is read from the base layer by matrix position, so it works
  with Fn held or released. Only a letter ends the prefix; it lapses after 2 s.
- Chords already bound in the owner's Karabiner config are reused: Signal
  Cmd+F23, Discord Ctrl+Opt+F23, WhatsApp Opt+F23, Safari Ctrl+Shift+F23,
  Outlook Cmd+F24, Firefox F14. New: iTerm2 Opt+F24, Roon Ctrl+Opt+F24,
  iMessage Ctrl+Shift+F24, VS Code Ctrl+Cmd+F24, Calculator Shift+Opt+F24,
  Claude Opt+Cmd+F24.
- Built against QMK 0.34.8 (the firmware tree was merged up from 0.33.11 at
  the owner's request before this task's builds).

## 1. Let a keymap bring its own layers to the shared tradhhkb code
**Files:** `layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c`
**Action:** Put the `keymaps` table behind `#ifndef TRADHHKB_NO_LAYERS`, so FrogEC can reuse the OS detection, the leader sequences, the EC60X wiring and the caps lock indicator with its own layers.
**Verify:** `qmk compile -c -kb cipulot/ec_60x -km tradhhkb` exits 0, and the `keymaps` table read from the new ELF is byte-identical to the one from the build made before the change (both on QMK 0.34.8). Testing scope: the strong area is a moved matrix position that compiles cleanly; the before/after table comparison catches it. Testing stops there.

## 2. FrogEC keymap and Karabiner rules
**Files:** `keyboards/cipulot/ec_60x/keymaps/frogec/{keymap.c,config.h,rules.mk,keymap.json,karabiner_goto_app.json}` (new)
**Action:** The keymap with the six decisions above, on the `tradhhkb` adapter with `TRADHHKB_BOTTOM_ROW_7U`. A Karabiner complex-modifications file maps all twelve chords to their apps by bundle identifier. It is not installed.
**Verify:** `qmk compile -c -kb cipulot/ec_60x -km frogec` exits 0. The `keymaps` table decoded from the ELF equals the `tradhhkb_frogmini` table at every matrix position except the ones this task changes (Fn on layer 0; Esc, W, E, A, S, D, G, X, C, V on layer 1), and those hold the expected keycodes. The ELF links tap dance and select word. The Karabiner file parses as JSON, and each of its twelve chords equals the chord in the keymap's go-to table. Testing scope: same strong area, plus the chord table, where a mismatch between the two files would fail silently on the host. Tap timing itself has no host harness here and is checked on the board by the owner. Testing stops there.

## 3. Calibration-safe images
**Files:** none tracked (`*.bin` is ignored)
**Action:** Cut the built image into sector 0 (`0x08000000`, 16 KiB) and the code from `0x08008000`, leaving out settings sector 1, as for `tradhhkb_frogmini`. No flashing.
**Verify:** sector 0 + the image's own bytes for sector 1 + the app file reproduce the built `.bin` byte for byte.

## Outcome

- Shipped: layers guard in the shared layout `280a68c`, FrogEC keymap and Karabiner rules `892d5de`, go-to letter fix `54acf3e`.
- Verified on QMK 0.34.8: clean builds of `cipulot/ec_60x:tradhhkb`, `cipulot/ec_60x:tradhhkb_frogmini`, `cipulot/ec_60x:frogec` and `geonworks/frogmini/fmh:tradhhkb`. The HHKB build's `keymaps` table is byte-identical before and after the guard. The FrogEC table differs from the `tradhhkb_frogmini` table at exactly the 11 intended positions, each holding the expected keycode. The ELF links tap dance, select word, leader, autocorrect and VIA. The 12 chords in the keymap equal the 12 in `karabiner_goto_app.json` and are distinct.
- Deviation: the first FrogEC commit read the go-to letter in `process_record_user`, where the select word module had already taken W and E while Fn was held. Review caught it before any flash; the fix moves it to `pre_process_record_user`.
- Images: `ec60x_frogec_sector0.bin` and `ec60x_frogec_app.bin` in the repo root (ignored by git). With the image's all-zero sector 1 between them they reproduce the built `.bin` byte for byte.
- Not done: nothing was flashed, and the Karabiner rules were not installed. Tap timing (the 250 ms window) has no host harness and is for the owner to try on the board.

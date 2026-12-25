# Task: tradhhkb on the HHKB Pro Classic (Cipulot EC60X SE)

Make the shared `tradhhkb` keymap build for `cipulot/ec_60x` as well as
`geonworks/frogmini/fmh`, with the owner's requested behavior.

## 1. Baseline the existing layout
**Files:** `layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/{keymap.c,config.h,rules.mk,keymap.json,fnlayer.json,fnlayer.png}`
**Action:** Commit the untracked layout exactly as found, so the next diffs are reviewable. `secrets.h` and `*.bak` stay ignored.
**Verify:** `git show --stat HEAD` lists those six files and no `secrets.h`.

## 2. Shared keymap behavior
**Files:** `tradhhkb/keymap.c`, `tradhhkb/autocorrect_data.h` (new)
**Action:**
- OS detection: macOS/iOS keeps stock HHKB mods; any other host swaps Alt and GUI on both sides through `keymap_config.swap_*`.
- Fn layer: Fn+A = Vol Down, Fn+S = Vol Up (stock), and `QK_BOOT` on Fn+Esc.
- Generate `autocorrect_data.h` from the repo's `autocorrect.txt`.
- Leader stays on Fn+Z, compose (`KC_NUBS`) stays on Fn+Q.
**Verify:** `qmk compile -kb geonworks/frogmini/fmh -km tradhhkb` exits 0. The resolved layer table in the ELF shows `KC_VOLD` at Fn+A, `KC_VOLU` at Fn+S and `QK_BOOT` at Fn+Esc. The build log shows the custom dictionary's entry count, not QMK's default one. Testing scope: firmware has no host test harness, so a clean build plus the ELF keymap dump is the check. Testing stops there.

## 3. EC60X adapter keymap
**Files:** `keyboards/cipulot/ec_60x/keymaps/tradhhkb/{keymap.c,config.h,rules.mk,keymap.json}` (new)
**Action:** Define `LAYOUT_60_ansi_tsangan_split_bs_rshift` over `LAYOUT_all` with the true-HHKB wiring from the board's `matrix_diagram.md` and `keyboard.json` geometry: `0D` = `\`, `0E` = `` ` ``, `1D` = Backspace, `2D` = Enter, `30` = LShift, `3C`/`3D` = RShift, `3E` = Fn, `41` = Alt, `42` = ◇, `46` = Space, `4A` = ◇, `4B` = Alt. Then include the shared `keymap.c`, `config.h` and `rules.mk`, and enable VIA for this board only.
**Verify:** `qmk compile -kb cipulot/ec_60x -km tradhhkb` exits 0. An ELF dump of `keymaps` decoded per matrix position shows every position above holding the expected keycode on layers 0 and 1, and `KC_NO` on `31`, `1E`, `2C`, `44`, `48` and `4C`. Testing scope: this is the policy's strong area, because a wrong position compiles cleanly. The per-position dump is the check that catches it. Testing stops there.

## Outcome

- Shipped: baseline `0ff230a`, shared keymap behavior `ace1f49`, EC60X adapter `af2b9ad`.
- Verified: clean builds of `geonworks/frogmini/fmh:tradhhkb` and `cipulot/ec_60x:tradhhkb`. Decoding each ELF's `keymaps` table gave 0 mismatches against the expected keycode per matrix position (69 base and 29 Fn positions on the EC60X). Both images carry the 11,653-byte custom dictionary, and `via_ec.o` is linked into the EC60X build.
- Deviation: the first Frog Mini build silently used QMK's default dictionary because of a stale object file (`__has_include` of a new header does not trigger a rebuild). A clean build (`-c`) fixed it.
- Not done: `qmk.json` targets are left for roadmap phase 1, because CI has no `secrets.h`.
- Follow-up `fe7fd2b`: LTO off for the EC60X build. The wiring was cross-checked against Cipulot's VIA definition (variant "EC60X | EC60X-SE", 6U HHKB bottom row).

# Task: frogec

## What shipped

- New keymap cipulot/ec_60x:frogec for the Frog Mini EC (Cipulot EC60X SE, 7u HHKB bottom row): a traditional HHKB base and Fn layer with Fn double tap for Compose, Fn+W/E to select word/line, bootloader on Fn+Esc tapped three times (Fn+Esc alone sends Esc), Mute/Vol Down/Vol Up on Fn+X/C/V, and on macOS Fn+RShift+A/S/D for Cmd+Shift+3/4/5 and Fn+G plus a letter to go to one of 12 apps through Karabiner-Elements (rules in karabiner_goto_app.json, not installed). The shared tradhhkb layout gained a TRADHHKB_NO_LAYERS guard; the HHKB Pro Classic build's compiled keymap table is byte-identical before and after. Verified on QMK 0.34.8 by clean builds of frogec, tradhhkb, tradhhkb_frogmini and geonworks/frogmini/fmh:tradhhkb, a keymap table decode (FrogEC differs from tradhhkb_frogmini at exactly the 11 intended positions) and a chord-for-chord match between the keymap and the Karabiner file. Calibration-safe images ec60x_frogec_sector0.bin and ec60x_frogec_app.bin are cut and checked against the built .bin. Nothing was flashed; tap timing is for the owner to try on the board.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 280a68c06cf03643749c681f82ebaa1fdbfbda1d | refactor(tradhhkb): let an including keymap bring its own layers |
| 1 | 892d5de0e98899783e074919fa42d4f77c8feed1 | feat(ec_60x): FrogEC keymap for the Frog Mini EC |
| 1 | 54acf3e50cb951a567e9a5c83a08a2b3e1063033 | fix(ec_60x): FrogEC go-to letter wins over the Fn layer's own key |
| 1 | d92af3e4488f9ec796389c061df8c9cbb0002af1 | docs: task plan frogec |

## Files

### Task 1: frogec

- **Files:** .planning/tasks/frogec/PLAN.md, keyboards/cipulot/ec_60x/keymaps/frogec/config.h, keyboards/cipulot/ec_60x/keymaps/frogec/karabiner_goto_app.json, keyboards/cipulot/ec_60x/keymaps/frogec/keymap.c, keyboards/cipulot/ec_60x/keymaps/frogec/keymap.json, keyboards/cipulot/ec_60x/keymaps/frogec/rules.mk, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c

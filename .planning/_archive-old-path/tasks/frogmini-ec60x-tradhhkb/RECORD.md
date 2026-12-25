# Task: frogmini-ec60x-tradhhkb

## What shipped

- New keymap cipulot/ec_60x:tradhhkb_frogmini gives the Frog Mini EC (Cipulot EC60X SE, 7u HHKB bottom row) the shared tradhhkb layout with caps word, leader, autocorrect, compose on Fn+Q and the caps-lock-only RGB strip (owner's decision: no underglow). It reuses the tradhhkb adapter, whose right-hand bottom row (4A, 4B, 4C) is now selected by TRADHHKB_BOTTOM_ROW_7U; the HHKB Pro Classic build's compiled keymap table is unchanged. Verified by clean builds of both keymaps and a per-matrix-position decode of the Frog Mini keymap table against Cipulot's VIA definition (33 positions, 0 mismatches; differs from the HHKB table at 4A, 4B and 4C only). Calibration-safe images ec60x_frogmini_sector0.bin and ec60x_frogmini_app.bin are cut and checked against the built .bin. Nothing was flashed.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | abea3d866e61d30339b69d93bb3ed117ee9e4896 | refactor(ec_60x): selectable bottom row in the tradhhkb adapter |
| 1 | f63d36f324851244ddb3822fa472584648a3b67b | feat(ec_60x): tradhhkb keymap for the Frog Mini EC |
| 1 | 38848bc383c9f9a2b2d6825162b647affac12ec2 | docs: task plan frogmini-ec60x-tradhhkb |

## Files

### Task 1: frogmini-ec60x-tradhhkb

- **Files:** .planning/tasks/frogmini-ec60x-tradhhkb/PLAN.md, keyboards/cipulot/ec_60x/keymaps/tradhhkb/keymap.c, keyboards/cipulot/ec_60x/keymaps/tradhhkb_frogmini/config.h, keyboards/cipulot/ec_60x/keymaps/tradhhkb_frogmini/keymap.c, keyboards/cipulot/ec_60x/keymaps/tradhhkb_frogmini/keymap.json, keyboards/cipulot/ec_60x/keymaps/tradhhkb_frogmini/rules.mk, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c

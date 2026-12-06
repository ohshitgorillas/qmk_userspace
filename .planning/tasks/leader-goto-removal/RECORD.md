# Task: leader-goto-removal

## What shipped

- The Leader single-letter go-to shortcuts are removed from the shared tradhhkb keymap (owner's decision; Windows go-to is deferred). Go to app remains on FrogEC's Fn+G only, and karabiner_goto_app.json moves back beside the FrogEC keymap. Verified by clean builds on QMK 0.34.8 of cipulot/ec_60x:frogec, :tradhhkb, :tradhhkb_frogmini and geonworks/frogmini/fmh:tradhhkb, each EC60X keymap table byte-identical to its build before the change. FrogEC flash images recut and checked against the built .bin. Nothing was flashed.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 216e0d29562dd596921c43d9065c2cdbaf057f54 | feat(tradhhkb): remove the Leader go-to shortcuts |

## Files

### Task 1: leader-goto-removal

- **Files:** keyboards/cipulot/ec_60x/keymaps/frogec/karabiner_goto_app.json, keyboards/cipulot/ec_60x/keymaps/frogec/keymap.c, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c

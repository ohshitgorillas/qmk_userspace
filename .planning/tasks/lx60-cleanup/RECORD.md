# Task: lx60-cleanup

## What shipped

- Cleanup of the shared 60% keymap (LX60 and Al.6/Bastion60) plus one feature. Items the owner approved:
- Tofu60 leftovers removed: qmk.json target, keyboards/dztech/tofu60, tofu60-2.png, the broken tofu60-2fn.png README link, the gtofu line in PROJECT.md; the three root Tofu60 .uf2 files went to the Trash.
- config.h from 80 lines to 25: only the four RGBLIGHT_EFFECT undefs the Bastion60 builds in remain; both images byte-identical, and a positive control showed those four save 1188 bytes.
- keymap.c: named layers and one is_caps_layer_tap() helper for the three tap-hold callbacks; keymaps tables identical, images +56/+64 bytes from inlining.
- Triple-tap Fn+Esc enters the bootloader (FrogEC's TD_BOOT); exactly one keymaps word changed on each board.
- Not done (out of scope): TD_SELW, the README's timing and meme drift, the Neo60 and Zed60 keymap copies.
- Verified: luminkey/lx60 and cannonkeys/bastion60 build with no warnings (built only, not flashed). risk_surface review (inconclusive scan): cad-reviewer-medium returned 0 findings.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | b065d3c944670979350a8265eca1c129a1dca705 | chore: remove the Tofu60 leftovers |
| 1 | 7daa78cc75a42adc2729002959e406f48742c1da | docs: drop the removed gtofu keymap from PROJECT.md |
| 1 | 1a7a130261c5b26341db7687a44597c54b8f3180 | refactor(60%): keep only the config.h lines that change the firmware |
| 1 | 79f0fc9f0fb91e2672bea9eb46265a82eb51323f | refactor(60%): name the layers and fold the Caps timing callbacks |
| 1 | 7f00d073a4421052c98b4be242e5be189b740017 | feat(60%): triple-tap Fn+Esc for the bootloader |
| 1 | fc6671e9a9b6f8f6590af12a806f13fe7d40b6e3 | docs: task plan lx60-cleanup |
| 1 | 4a7185f6d9da82ea82370aada2de77444af1a122 | docs: risk review lx60-cleanup |

## Files

### Task 1: lx60-cleanup

- **Files:** .planning/PROJECT.md, .planning/tasks/lx60-cleanup/ADJUDICATION-risk_surface-eba243e-fc6671e.json, .planning/tasks/lx60-cleanup/PLAN.md, .planning/tasks/lx60-cleanup/REVIEW-risk_surface-eba243e-fc6671e.md, keyboards/dztech/tofu60/keyboard.json, keyboards/dztech/tofu60/matrix_diagram.md, keyboards/dztech/tofu60/readme.md, layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/README.md, layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/config.h, layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/keymap.c, layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/tofu60-2.png, qmk.json

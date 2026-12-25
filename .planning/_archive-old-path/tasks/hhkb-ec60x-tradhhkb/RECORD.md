# Task: hhkb-ec60x-tradhhkb

## What shipped

- Shared tradhhkb keymap now builds for the HHKB Pro Classic Type-S on a Cipulot EC60X SE (cipulot/ec_60x) through an adapter keymap with the true-HHKB wiring, as well as for the Frog Mini FMH. Alt and GUI swap for non-Apple hosts, volume keys match stock, QK_BOOT is on Fn+Esc, the custom autocorrect dictionary is compiled in, and VIA is on for the EC60X only. Verified by clean builds and a per-matrix-position decode of each compiled keymap table (0 mismatches). risk_surface review: 0 findings.
- Follow-up fe7fd2b turns LTO off for the EC60X build only, so Cipulot's EC scanning code compiles as upstream builds it. The wiring was independently confirmed against Cipulot's VIA definition for ec_60x (variant 'EC60X | EC60X-SE', 6U HHKB bottom row on 4,10 and 4,11).

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 0ff230a977b98d59f1b55bd4039ab9059f42c11f | chore(tradhhkb): track the existing traditional HHKB layout |
| 1 | ace1f493c872f2f561edf908035c9ddb4b950f42 | feat(tradhhkb): OS-detected Alt/GUI swap, stock volume keys, bootloader key |
| 1 | af2b9ad60bf52d9b172aa5b6c5ef46849e437533 | feat(ec_60x): tradhhkb adapter for the HHKB Pro Classic on a Cipulot EC60X SE |
| 1 | ff5cb2fcb860a2b291d87bae957bcce57713cad6 | docs: task plan hhkb-ec60x-tradhhkb |
| 1 | 64dad9b6048a5748e93a5dc99486bf9c6d237b0f | docs: task record hhkb-ec60x-tradhhkb |
| 1 | fe7fd2b64343c0640d33408024e8243eab90a819 | fix(ec_60x): build tradhhkb without LTO |

## Files

### Task 1: hhkb-ec60x-tradhhkb

- **Files:** .planning/config.json, .planning/tasks/hhkb-ec60x-tradhhkb/ADJUDICATION-risk_surface-845846d-ff5cb2f.json, .planning/tasks/hhkb-ec60x-tradhhkb/PLAN.md, .planning/tasks/hhkb-ec60x-tradhhkb/RECORD.md, keyboards/cipulot/ec_60x/keymaps/tradhhkb/config.h, keyboards/cipulot/ec_60x/keymaps/tradhhkb/keymap.c, keyboards/cipulot/ec_60x/keymaps/tradhhkb/keymap.json, keyboards/cipulot/ec_60x/keymaps/tradhhkb/rules.mk, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/autocorrect_data.h, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/config.h, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/fnlayer.json, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/fnlayer.png, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.json, layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/rules.mk

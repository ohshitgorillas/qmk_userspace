# Task: userspace-shared-hooks

## What shipped

- Leader sequences and OS detection moved into users/ohshitgorillas as the one shared copy: FrogEC's Leader set without the go-to sequences, and OS detection with a per-keymap choice of default layer or Alt/GUI swap. frogec, osg_h60 and tradansi join through USER_NAME; key tables verified byte-identical to baseline.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | ba3e9f779493b72d5c336405a93cf3112705e95d | refactor(users): one Leader set and OS detection for every board |
| 1 | be6cc49815c10b4b2239ddf553a16dd51c5a68aa | feat(frogec): FrogEC layout on the shared userspace |
| 1 | efa679af86444f048d485611d3bc3cf0bbc0036b | feat: osg_h60 and tradansi get the shared Leader sequences |

## Files

### Task 1: userspace-shared-hooks

- **Files:** keyboards/keebsforall/freebirdtkl/keymaps/tradansi/config.h, keyboards/keebsforall/freebirdtkl/keymaps/tradansi/keymap.c, keyboards/keebsforall/freebirdtkl/keymaps/tradansi/keymap.json, keyboards/keebsforall/freebirdtkl/keymaps/tradansi/rules.mk, layouts/60_ansi_tsangan_split_bs_rshift/osg_h60/config.h, layouts/60_ansi_tsangan_split_bs_rshift/osg_h60/keymap.c, layouts/60_ansi_tsangan_split_bs_rshift/osg_h60/keymap.json, layouts/60_ansi_tsangan_split_bs_rshift/osg_h60/rules.mk, layouts/60_hhkb/frogec/autocorrect_data.h, layouts/60_hhkb/frogec/config.h, layouts/60_hhkb/frogec/fnlayer.json, layouts/60_hhkb/frogec/fnlayer.png, layouts/60_hhkb/frogec/keymap.c, layouts/60_hhkb/frogec/keymap.json, layouts/60_hhkb/frogec/rules.mk, users/ohshitgorillas/README.md, users/ohshitgorillas/ohshitgorillas.c, users/ohshitgorillas/ohshitgorillas.h, users/ohshitgorillas/osg60.c

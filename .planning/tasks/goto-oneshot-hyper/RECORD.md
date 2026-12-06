# Task: goto-oneshot-hyper

## What shipped

- FrogEC's go to app (Fn+G) is now QMK's built-in one-shot Hyper key, OSM(MOD_HYPR), kept macOS only by one line that blocks the key on other hosts (owner's decision). The hand-written prefix state, 2-second timeout, position lookup and pre-process interception are deleted. Fn+G then a letter still sends Hyper+letter. Verified by a clean build of cipulot/ec_60x:frogec on QMK 0.34.8; the keymap table differs from the previous build at the Fn+G position only (0x52AF, one-shot Hyper). Flash images recut and checked against the built .bin. Nothing was flashed; the one-shot behavior is for the owner to try on the board.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 1fa4774e12eadea5c90eedb3b637ee9dffd1b65d | refactor(ec_60x): FrogEC go to app is QMK's one-shot Hyper |

## Files

### Task 1: goto-oneshot-hyper

- **Files:** keyboards/cipulot/ec_60x/keymaps/frogec/config.h, keyboards/cipulot/ec_60x/keymaps/frogec/keymap.c

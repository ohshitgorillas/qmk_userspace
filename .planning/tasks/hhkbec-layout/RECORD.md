# Task: hhkbec-layout

## What shipped

- New `hhkbec` keymap in layouts/60_hhkb_true/hhkbec for the true HHKB on a Cipulot EC60X SE with the 6U spacebar (LAYOUT_60_hhkb_true), built on frogec: same Fn tap dance (double tap for Compose), triple-tap Fn+Esc bootloader, Leader and select word/line on Fn+Q/W/E, caps indicator, OS Alt/GUI swap, config and rules. Per the owner's decision, Fn+A/S/D/F are the stock Vol Down, Vol Up, Mute and Eject, the macOS screenshot shortcuts sit on Fn+Z/X/C and one-shot Hyper on Fn+V. Verified by a clean build of cipulot/ec_60x:hhkbec and a per-matrix-position decode of the ELF keymaps table against frogec's: the only differences are the right GUI and Alt on 4,10 and 4,11 (KC_NO on 4,12) and the Fn layers at A/S/D/F and Z/X/C/V. The build needed a layouts/default/60_hhkb_true folder in the firmware checkout (~/qmk), added there uncommitted, because QMK drops a community layout that has no such folder.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 6e6e97dc9a38ab0fe3549b15ad994b6771f2cc1a | feat(hhkbec): true HHKB layout for the EC60X SE with a 6U spacebar |

## Files

### Task 1: hhkbec-layout

- **Files:** layouts/60_hhkb_true/hhkbec/config.h, layouts/60_hhkb_true/hhkbec/keymap.c, layouts/60_hhkb_true/hhkbec/keymap.json, layouts/60_hhkb_true/hhkbec/rules.mk

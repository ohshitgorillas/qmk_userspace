# Task: engram-boot-sounds-caps-colors

## What shipped

- The owner decided three things for the Engram Planck keymap: a bootloader on Func+Esc tapped three times as on the other keymaps, sounds on some state changes, and a distinct full-brightness color for each caps mode.
- Func+Esc is now TD_BOOT, the same tap dance the 60% and TKL keymaps use. The underglow is blue for Caps Word, cyan for Caps Message and white for Caps Lock; Caps Word had no light before and Caps Message was white at two thirds.
- The speaker plays one, two or three rising notes for Caps Word, Caps Message and Caps Lock, two falling notes when one turns off, a tick for the Leader key and a rising or low falling pair for a sequence that matched or did not.
- The shared Leader list in users/ohshitgorillas now reports how a sequence ended through a weak leader_end_keymap(bool matched), which only the Engram keymap defines.
- Left out: a sound for a layer locking or unlocking, since gorilla_layers has no hook or getter for the lock and the module is its own repository; and the Func layer picture, which does not show the bootloader on Esc yet. All four qmk.json targets compile; nothing was flashed.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | bb2bbb0775b26eafed53bde4edf86dbf23f06053 | feat(planck): Engram gets a bootloader on Func+Esc, a color for each caps mode and sounds |
| 1 | fe896ce3eabb1d62e595c0e31149b60382aefc1c | docs(planck): Engram's README covers the bootloader, caps colors and sounds |

## Files

### Task 1: engram-boot-sounds-caps-colors

- **Files:** layouts/ortho_4x12_2u_right/engram/README.md, layouts/ortho_4x12_2u_right/engram/keymap.c, users/ohshitgorillas/ohshitgorillas.c, users/ohshitgorillas/ohshitgorillas.h

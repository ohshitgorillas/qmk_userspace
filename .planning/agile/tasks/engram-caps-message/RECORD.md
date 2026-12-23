# Task: engram-caps-message

## What shipped

- The Engram Planck's bottom-right Caps key: one tap toggles Caps Word, two taps turn on Caps Message (Caps Lock until Enter), three taps turn on Caps Lock, and one tap turns off whichever Caps Lock is on.
- Caps Message is a new community module, ohshitgorillas/caps_message, from its own repository (qmk-caps-message), added to qmk_modules at 0606a9d.
- The underglow, as the owner decided: two-thirds brightness for Caps Message, full for Caps Lock, off for Caps Word.
- The risk check matched nothing and was inconclusive only because of the submodule bump; the module's code was reviewed in its own repository, so no second review ran.
- Not yet flashed.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 8370ad6205e7a1cef7d76e6666f3faabd5e5c806 | feat(planck): Engram's Caps key gets Caps Message on two taps |

## Files

### Task 1: engram-caps-message

- **Files:** layouts/ortho_4x12_2u_right/engram/README.md, layouts/ortho_4x12_2u_right/engram/keymap.c, layouts/ortho_4x12_2u_right/engram/keymap.json, modules/ohshitgorillas

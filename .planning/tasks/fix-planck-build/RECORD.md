# Task: fix-planck-build

## What shipped

- The Planck rev7 keymap builds again (qmk compile -kb planck/rev7 -km ohshitgorillas from ~/qmk exits 0, 86258-byte .bin). It had not built since b6b0482 moved it to layouts/planck_1x2uR: planck/rev7 declares only the ortho_4x12 and planck_mit community layouts (and community layout names must be lowercase), so that folder was never searched. The build instead picked a stale tracked keymap at ~/qmk/keyboards/planck/rev7/keymaps/ohshitgorillas, whose rules.mk named a missing osgplanck.c. That was the error the xcase-bugfix and userspace-shared-hooks records blamed on the userspace rules.mk. The keymap now lives in userspace keyboards/planck/rev7/keymaps/ohshitgorillas, with the osgplanck.c line dropped. The stale copy was removed from the firmware fork in ~/qmk commit ba3631b3e2 on master (owner's decision), not pushed. Not flashed or tested on the keyboard.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 7a809d4610f75e068f6f26f63c86c8754602476b | fix(planck): build the keymap from the keyboard's keymaps folder |
| 1 | 464731bd11ec64e41f8c0b78bed7ea87fe4f9911 | docs: point PROJECT.md at the Planck keymap's new folder |
| 1 | 2fc3f2990df8e2faba5a833758ce4ef57a2a5993 | docs(planck): fix relative links after the keymap moved two levels deeper |

## Files

### Task 1: fix-planck-build

- **Files:** .planning/PROJECT.md, README.md, keyboards/planck/rev7/keymaps/ohshitgorillas/README.md, keyboards/planck/rev7/keymaps/ohshitgorillas/config.h, keyboards/planck/rev7/keymaps/ohshitgorillas/keymap.c, keyboards/planck/rev7/keymaps/ohshitgorillas/keymap.json, keyboards/planck/rev7/keymaps/ohshitgorillas/planck-base.json, keyboards/planck/rev7/keymaps/ohshitgorillas/planck-base.png, keyboards/planck/rev7/keymaps/ohshitgorillas/planck-function.json, keyboards/planck/rev7/keymaps/ohshitgorillas/planck-function.png, keyboards/planck/rev7/keymaps/ohshitgorillas/planck-lower.json, keyboards/planck/rev7/keymaps/ohshitgorillas/planck-lower.png, keyboards/planck/rev7/keymaps/ohshitgorillas/planck-raise.json, keyboards/planck/rev7/keymaps/ohshitgorillas/planck-raise.png, keyboards/planck/rev7/keymaps/ohshitgorillas/planck.jpg, keyboards/planck/rev7/keymaps/ohshitgorillas/review.md, keyboards/planck/rev7/keymaps/ohshitgorillas/rules.mk

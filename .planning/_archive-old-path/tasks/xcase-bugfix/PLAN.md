# Task: xcase-bugfix

Bug-fix pass on the `xcase` community module (`modules/ohshitgorillas/xcase`,
its own repository `qmk-xcase`). Keycodes and function signatures stay as they
are. Commits land on a local `xcase-bugfix` branch in the xcase repository;
nothing is pushed and the parent's submodule pointers are not moved.

## Task 1: fix the defects in `xcase.c`

**Files:** `modules/ohshitgorillas/xcase/xcase.c`

**Action:**
1. `enable_xcase_with(OS_LSFT / OS_RSFT)` returns at the modifier guard before the camelCase case is reached. Resolve the shift forms first.
2. A held mod-tap or layer-tap is treated as its tap key: a held `LT(n, KC_SPC)` sends a delimiter and blocks the layer, a held `MT(mod, KC_ESC)` ends the mode. Pass holds through untouched.
3. Space with Ctrl, Alt or GUI held is replaced by a delimiter chord. Pass it through.
4. The active delimiter is stored in the user's exclusion list, so exit deletes a user-added key, re-enabling leaks a slot and `XCASE_OFF` while inactive removes the previous delimiter. Compare against the active delimiter in the check instead.
5. Double-space exit leaves the pending one-shot shift (camelCase) and the Caps Lock toggle (Caps Lock delimiter) in place. Undo both.
6. The rejection switch tests the full keycode, so `S(KC_SPC)` is accepted. Test the basic keycode.
7. Compile out the one-shot calls under `NO_ACTION_ONESHOT` and the `tap.count` read under `NO_ACTION_TAPPING`.

**Verify:** a host harness in the session scratchpad compiles `xcase.c` against
the real `keycodes.h`, `quantum_keycodes.h` and `modifiers.h` from `~/qmk`,
with the output and modifier calls stubbed to record what is sent. One check
per item 1-6 fails on the code at `b58bc6b` and passes after the fix, and the
checks of unchanged behavior (snake, kebab, double-space exit, exit on a
symbol) pass on both. `qmk compile -kb planck/rev7 -km ohshitgorillas` exits 0.
Testing stops there: nothing is flashed, and timing on a real board is not
tested.

## Task 2: readme and module metadata

**Files:** `modules/ohshitgorillas/xcase/readme.md`, `modules/ohshitgorillas/xcase/qmk_module.json`

**Action:** declare `delimiter` in the first dynamic-delimiter example, bring
the exit and exclusion text in line with task 1, add the repository `url` to
`qmk_module.json`.

**Verify:** the example compiles as written inside the harness build; `qmk
compile` of the same target still exits 0 with the edited `qmk_module.json`.

## Outcome

Shipped on the local `xcase-bugfix` branch of the xcase repository, not pushed: `ba783a0` (a comment typo that was already uncommitted in the working tree), `9199ff1` (task 1), `2693822` (task 2), `8229db6` (two defects in `9199ff1` found on review: modified international keys such as `S(KC_INT1)` were refused as delimiters, and a `NO_ACTION_ONESHOT` build still called `get_oneshot_mods()`). The parent's submodule pointers are unmoved.
The harness (32 checks) shows 17 failures on `b58bc6b` and 0 at `8229db6`; the 12 unchanged-behavior checks pass on both, and it links and passes with `NO_ACTION_ONESHOT` defined (28 checks, the camelCase ones compiled out). The readme's first dynamic-delimiter example compiles.
Deviation: `qmk compile -kb planck/rev7 -km ohshitgorillas` fails before and apart from this task, because `layouts/planck_1x2uR/ohshitgorillas/rules.mk` names an `osgplanck.c` that does not exist (`xcase.c` itself compiled in that build). `qmk compile -kb dztech/tofu60 -km ohshitgorillas`, which also lists the module, exits 0 and stood in. Builds run from `~/qmk`, single job.
Also beyond the plan's list: a shifted delimiter typed by hand (Shift held plus its base key) now keeps the mode on. Nothing was flashed or typed on a board.

Follow-up at the owner's request: `148b33a` moves the two long key lists out of `xcase.c` into a private header, `xcase_keys.h`. No behavior change: `is_xcase_exclusion_keycode` and `enable_xcase_with` answer the same as `8229db6` for all 65536 keycodes, the harness still passes 32 of 32, and `dztech/tofu60` `ohshitgorillas` builds.

Second follow-up at the owner's request: `bcda93c` adds a weak `xcase_set_user(bool)` callback, `XCASE_IDLE_TIMEOUT` (default off, adds the `housekeeping_task` hook) and `XCASE_MAX_EXCLUSION_KEYCODES` (default 16). The harness passes with defaults (38 checks), with the timeout on (42), with a 32-entry list (38) and with the timeout on and no one-shot mods (37). `dztech/tofu60` `ohshitgorillas` builds with defaults and with both options set through `EXTRAFLAGS`. Not tested on a keyboard.

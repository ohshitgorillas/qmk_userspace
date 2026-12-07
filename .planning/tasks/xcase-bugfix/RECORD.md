# Task: xcase-bugfix

## What shipped

- Bug-fix pass on the xcase community module. The code commits are in the xcase repository (qmk-xcase) on a local branch xcase-bugfix, not pushed: ba783a0 (comment typo already in the working tree), 9199ff1 (fixes in xcase.c), 2693822 (readme and module url), 8229db6 (review follow-up: modified international keys stay valid delimiters, NO_ACTION_ONESHOT builds link). This repository carries only the task plan; the submodule pointers are unmoved.
- Fixed: one-shot shift refused as the camelCase delimiter; held mod-tap and layer-tap read as their tap key; Space under Ctrl, Alt or GUI replaced by a delimiter; the active delimiter stored in the user's exclusion list; double-space exit leaving a one-shot shift or a Caps Lock toggle behind; delimiter rejection bypassed by a modifier.
- Checked with a 32-check host harness (17 failed before, 0 after) and a clean build of dztech/tofu60 ohshitgorillas. Not tested on a keyboard. planck/rev7 ohshitgorillas does not build, for a reason apart from this task: its rules.mk names a missing osgplanck.c.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 7da52f5b9c2d9aee1e45c0be826c8dd940587372 | docs: task plan xcase-bugfix |
| 1 | db18cf239148332bd4612aa1d192d6e3ca99bd76 | docs: task record xcase-bugfix |

## Files

### Task 1: xcase-bugfix

- **Files:** .planning/tasks/xcase-bugfix/PLAN.md, .planning/tasks/xcase-bugfix/RECORD.md

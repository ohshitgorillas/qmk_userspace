# Task: xcase-bugfix

## What shipped

- Bug-fix pass on the xcase community module. The code commits are in the xcase repository (qmk-xcase) on a local branch xcase-bugfix, not pushed: ba783a0 (comment typo already in the working tree), 9199ff1 (fixes in xcase.c), 2693822 (readme and module url). This repository carries only the task plan; the submodule pointers are unmoved.
- Fixed: one-shot shift refused as the camelCase delimiter; held mod-tap and layer-tap read as their tap key; Space under Ctrl, Alt or GUI replaced by a delimiter; the active delimiter stored in the user's exclusion list; double-space exit leaving a one-shot shift or a Caps Lock toggle behind; delimiter rejection bypassed by a modifier.
- Checked with a 29-check host harness (17 failed before, 0 after) and a clean build of dztech/tofu60 ohshitgorillas. Not tested on a keyboard. planck/rev7 ohshitgorillas does not build, for a reason apart from this task: its rules.mk names a missing osgplanck.c.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 7da52f5b9c2d9aee1e45c0be826c8dd940587372 | docs: task plan xcase-bugfix |

## Files

### Task 1: xcase-bugfix

- **Files:** .planning/tasks/xcase-bugfix/PLAN.md

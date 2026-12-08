# Task: xcase-delimiter-no-timeout

## What shipped

- Leader, x, c (the dynamic xcase delimiter) no longer times out: QMK closed a leader sequence LEADER_TIMEOUT (400 ms) after its first key, so x, c, Shift+Opt+- ended after x, c at a normal pace and the Shift+Opt+- reached the Mac as a plain em dash. Now housekeeping_task_user keeps the leader open while the sequence is x, c, and leader_add_user ends it the moment the delimiter's key is pressed (the first key that is not Shift, Alt/Opt or a layer key).
- A held home-row Shift or Opt mod-tap is stored as KC_LSFT / KC_LALT instead of its letter (process_record_user), so Shift+Opt from the home row works too.
- Checked in a host harness (QMK leader.c, process_leader.c, this userspace file and xcase.c on a fake clock): fast, normal-pace, 8-second-pause, home-row and right-side Shift+Opt+- all give an em dash delimiter; plain - gives kebab-case; Leader m e and s c unchanged. Before the fix, normal pace reproduced the owner's report. luminkey/lx60 ohshitgorillas builds from ~/qmk. Not flashed or tested on a keyboard; the other boards were not built.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 25345b0faab06b340d4bb842117f44893cb34ca3 | fix(leader): Leader, x, c waits for its delimiter with no timeout |

## Files

### Task 1: xcase-delimiter-no-timeout

- **Files:** users/ohshitgorillas/ohshitgorillas.c

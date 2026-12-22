# Task: xcase-readability

## What shipped

- Readability refactor of the xcase module (modules/ohshitgorillas/xcase), no behavior change. Items the owner approved:
- last_keycode, which was only ever compared to KC_SPC, is now the bool last_was_space.
- is_camel_case() and drop_pending_camel_shift() replace the repeated KC_LSFT checks and NO_ACTION_ONESHOT blocks.
- send_delimiter() and undo_delimiter() pull the two halves of the space branch out side by side.
- remove_xcase_exclusion_keycode moves the last entry into the gap instead of shifting the rest.
- The API docs live only in xcase.h now, the 'Keycode handled' comments and the stale file header are gone, and the header's is_xcase_exclusion_keycode doc now says it checks every exclusion.
- Not done (the owner left these out): splitting enable_xcase_with, extracting the mod-tap unwrap.
- xcase commits: 91719d7 36c4c89 180a4f3 6f568c7 0fceee2; qmk_modules pointer b65d4f0.
- Verified: cipulot/ec_60x frogec and hhkb both compile (compile only, not flashed). risk_surface review (inconclusive scan): cad-reviewer-medium returned 0 findings.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | c58fb7349034207904eb2685be23ebd8af68796e | chore: update ohshitgorillas modules for the xcase readability refactor |

## Files

### Task 1: xcase-readability

- **Files:** modules/ohshitgorillas

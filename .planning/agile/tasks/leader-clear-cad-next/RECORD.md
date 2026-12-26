# Task: leader-clear-cad-next

## What shipped

- Added the Leader sequence c, a, d to leader_end_user in users/ohshitgorillas/ohshitgorillas.c, the list every board shares.
- It sends "/clear", Enter, "/cad-next", Enter for Claude Code: clear the session, then take the agile path's next step.
- A 100 ms wait before each Enter lets the command menu settle, and 500 ms after the first Enter lets /clear finish; the waits are untested on hardware and may want tuning.
- The userspace README's sequence table lists the new sequence.
- Checked by building neo/neo60:ohshitgorillas, which compiled and linked; nothing was flashed.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 9a3e854879d4ffc751c08d1fbd6c1687eca083d9 | feat(userspace): Add Leader, c, a, d to type /clear, then /cad-next |

## Files

### Task 1: leader-clear-cad-next

- **Files:** users/ohshitgorillas/README.md, users/ohshitgorillas/ohshitgorillas.c

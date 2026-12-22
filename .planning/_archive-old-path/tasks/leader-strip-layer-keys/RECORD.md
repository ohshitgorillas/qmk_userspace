# Task: leader-strip-layer-keys

## What shipped

- leader_end_user now strips tap-dance and layer-switching keys from leader_sequence before matching, so Leader x c Fn+Tab reaches xcase as X, C, KC_CAPS and Caps Lock works as a delimiter. Verified: cipulot/ec_60x hhkb and frogec builds compile; host check of strip_layer_keys passes 5/5.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 2b36dc24aaf78ea99c87bd4db0d4f19769709ff3 | fix(leader): drop layer keys from the leader sequence |

## Files

### Task 1: leader-strip-layer-keys

- **Files:** users/ohshitgorillas/ohshitgorillas.c

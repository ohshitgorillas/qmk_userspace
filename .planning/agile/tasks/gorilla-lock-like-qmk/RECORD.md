# Task: gorilla-lock-like-qmk

## What shipped

- Gorilla Layers' GL_LOCK acts on the highest active layer again, as QMK's QK_LLCK does: it locks that layer, or unlocks it when it is the locked one. The owner decided it should be as similar to QMK as possible, undoing "locks the layer it is on" (97c7588, module 4540b57).
- Layers are left out through the new public weak is_gorilla_excluded(), which excludes nothing by default; GL_LOCK passes over an excluded layer and acts on the highest active layer beneath it. It replaces is_gorilla_lockable().
- Engram excludes every layer but Lower and Raise and works as before: Lower+Caps and Raise+Caps lock, Caps or Extend+Caps unlocks, Raise+Extend+Caps locks Raise.
- The module README was pulled from GitHub (02f0fa2) first. Commits: qmk-gorilla-layers d131406, qmk_modules d9d77bf, userspace cdb91e1. Host tests pass; Engram builds. The risk review raised nothing.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | cdb91e13fa7492c80e64ff0b0fc071693b32e6ed | fix(planck): Engram's GL_LOCK locks the highest active layer, as QK_LLCK does |

## Files

### Task 1: gorilla-lock-like-qmk

- **Files:** layouts/ortho_4x12_2u_right/engram/keymap.c, modules/ohshitgorillas

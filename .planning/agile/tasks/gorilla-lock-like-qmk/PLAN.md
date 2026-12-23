---
files:
  - modules/ohshitgorillas/gorilla_layers/gorilla_layers.c
  - modules/ohshitgorillas/gorilla_layers/gorilla_layers.h
  - modules/ohshitgorillas/gorilla_layers/tests/quantum.h
  - modules/ohshitgorillas/gorilla_layers/tests/test_gorilla_layers.c
  - modules/ohshitgorillas/gorilla_layers/README.md
  - modules/ohshitgorillas/README.md
  - layouts/ortho_4x12_2u_right/engram/keymap.c
---

# gorilla-lock-like-qmk: GL_LOCK acts on the highest active layer, as QK_LLCK does

## Goal

GL_LOCK behaves as close to QMK's QK_LLCK as possible: it locks the highest active
layer, or unlocks it when it is the locked one. A keymap leaves layers out with a
public exclusion function, `is_gorilla_excluded()`.

## Must be true when done

- With nothing excluded, GL_LOCK locks the highest active layer, wherever the key
  was found (a GL_LOCK on the base layer, reached through transparent keys, locks
  the layer held).
- GL_LOCK tapped while the highest active layer that isn't excluded is the locked
  one unlocks it.
- `is_gorilla_excluded()` is weak and excludes nothing by default; GL_LOCK passes
  over an excluded layer and acts on the highest active layer beneath it.
- Engram excludes Extend and works as before: Lower+Caps and Raise+Caps lock,
  Caps or Extend+Caps unlocks, Raise+Extend+Caps locks Raise.
- The module's host tests pass, and Engram's firmware builds.

## Context

The owner decided: as similar to QMK as possible; layers are left out through a
public exclusion function. The README starts from GitHub's 02f0fa2 (synced first).
Main's Engram still has the older `is_gorilla_lockable()`; the release branch has
97c7588 ("locks the layer it is on"), which the pull-in into it replaces.

## Tasks

### Task 1: the module and its tests and README (qmk-gorilla-layers repo)

- **Files:** gorilla_layers.c, gorilla_layers.h, tests/quantum.h, tests/test_gorilla_layers.c, README.md
- **Action:** pick the highest layer in layer_state that isn't excluded; lock it
  unless locked, otherwise unlock. Add the weak `is_gorilla_excluded()`.
- **Verify:** `make -C modules/ohshitgorillas/gorilla_layers/tests` prints only ok lines.
- **Pins:** tests/test_gorilla_layers.c

### Task 2: qmk_modules bumps gorilla_layers; its README summary

- **Files:** modules/ohshitgorillas/README.md
- **Action:** commit the submodule bump and the corrected one-paragraph summary.
- **Verify:** `git -C modules/ohshitgorillas status` is clean.

### Task 3: Engram excludes Extend; userspace bumps the modules

- **Files:** layouts/ortho_4x12_2u_right/engram/keymap.c
- **Action:** replace `is_gorilla_lockable()` with `is_gorilla_excluded()` returning
  true for every layer but Lower and Raise.
- **Verify:** `qmk compile` of Engram ends in a firmware file.

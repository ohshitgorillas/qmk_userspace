# Roadmap: ohshitgorillas' QMK Userspace

## Overview

The userspace already does its job, so the remaining work is upkeep: get every
board the owner uses onto the `qmk.json` build list and have each one build and
be documented. More phases get added with /cad-phase as new boards or features
come up.

## Phases

- [ ] **Phase 1: Build and docs upkeep** - Every board the owner uses builds from qmk.json and has a current README

## Phase Details

### Phase 1: Build and docs upkeep
**Goal:** Every board the owner uses builds from `qmk.json` and has a current README
**Depends on:** Nothing (first phase)
**Requirements:** BLD-01, DOC-01
**Success Criteria:**
1. `qmk userspace-compile` on a clean checkout exits 0 and writes one firmware image per `qmk.json` target
2. `qmk.json` lists `cipulot/ec_60x:tradhhkb` and `geonworks/frogmini/fmh:tradhhkb`
3. Every `qmk.json` target's keymap folder, or the layout README it points to, names the board and its hardware

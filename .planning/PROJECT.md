# ohshitgorillas' QMK Userspace

## What This Is

The owner's personal QMK userspace: keymaps, a shared userspace library, custom
community modules and an autocorrect dictionary for their own keyboards (60%
boards, a Planck rev7, an HHKB conversion). It builds out of tree against a
local `qmk_firmware` checkout and in CI through QMK's userspace workflow.

## Core Value

Every board the owner types on flashes from this repo with the layout they
expect, with no key dead or misplaced.

## Requirements

### Validated

- ✓ Shared 60% layout (`layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas`) with home-row mods, a Caps Lock function layer, leader sequences and OS-detected macOS / Windows-Linux base layers - pre-Cadence
- ✓ Board-specific ports of that layout for the Mechlovin ZED60 and Neo60 - pre-Cadence
- ✓ Traditional HHKB layout (`tradhhkb`) with caps word, leader, compose and autocorrect, built for the Geonworks Frog Mini FMH and 4pplet Waffling60 - pre-Cadence
- ✓ Planck rev7 keymap (`keyboards/planck/rev7/keymaps/ohshitgorillas`) - pre-Cadence
- ✓ Community modules `xcase` and `spongemock` (submodule `modules/ohshitgorillas`) used by the keymaps - pre-Cadence
- ✓ Custom autocorrect dictionary focused on mechanical typing errors (`autocorrect/`, `autocorrect.txt`) - pre-Cadence
- ✓ CI firmware build of every `qmk.json` target (`.github/workflows/build_binaries.yaml`) - pre-Cadence

### Active

Milestone v0.1.0.

- [ ] Every board the owner uses is a `qmk.json` build target that compiles, with its README current

### Out of Scope

- Keymaps for other people's boards beyond `gtofu` - this is a personal userspace
- Edits to the `qmk_firmware` checkout itself - nothing there is tracked here; board support gaps are bridged in this repo

## Context

- C firmware on QMK. Builds with `qmk compile -kb <board> -km <keymap>` from the userspace, or `qmk userspace-compile` for every `qmk.json` target. Local QMK home is `~/qmk`.
- Community layouts under `layouts/` are found only for boards that declare that layout. A board without one needs a keyboard-specific keymap under `keyboards/<board>/keymaps/`, as `mechlovin/zed60` has.
- Secrets used by leader macros live in one ignored file, `users/ohshitgorillas/secrets.h`. CI builds without it, so CI cannot build a keymap that has the Leader sequences.
- Built firmware images sit at the repo root and are ignored.
- There is no host-side test harness. A clean compile of each target is the only automated check, and it cannot catch a key mapped to the wrong matrix position.

## Constraints

- **Toolchain**: QMK master and the userspace build workflow - CI pins `qmk/qmk_firmware@master`
- **Privacy**: personal contact details stay in ignored `secrets.h` files - the repo is public

## Key Decisions

| Decision | Rationale | Outcome |
|----------|-----------|---------|
| One shared layout per physical arrangement under `layouts/` | Several boards share the 60% tsangan split arrangement; one keymap keeps them identical | ✓ good |
| OS detection selects macOS vs Windows/Linux modifiers | The owner moves boards between hosts | ✓ good |
| Personal data in ignored `secrets.h` | Public repo | ✓ good |

---
*Last updated: 2026-11-16 after /cad-adopt*

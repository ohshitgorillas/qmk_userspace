# Project

## From the old path

### What This Is

The owner's personal QMK userspace: keymaps, a shared userspace library, custom
community modules and an autocorrect dictionary for their own keyboards (60%
boards, a Planck rev7, an HHKB conversion). It builds out of tree against a
local `qmk_firmware` checkout and in CI through QMK's userspace workflow.

### Core Value

Every board the owner types on flashes from this repo with the layout they
expect, with no key dead or misplaced.

### Out of Scope

- Keymaps for other people's boards - this is a personal userspace
- Edits to the `qmk_firmware` checkout itself - nothing there is tracked here; board support gaps are bridged in this repo

### Constraints

- **Toolchain**: QMK master and the userspace build workflow - CI pins `qmk/qmk_firmware@master`
- **Privacy**: personal contact details stay in ignored `secrets.h` files - the repo is public

### Key Decisions

| Decision | Rationale | Outcome |
|----------|-----------|---------|
| One shared layout per physical arrangement under `layouts/` | Several boards share the 60% tsangan split arrangement; one keymap keeps them identical | ✓ good |
| OS detection selects macOS vs Windows/Linux modifiers | The owner moves boards between hosts | ✓ good |
| Personal data in ignored `secrets.h` | Public repo | ✓ good |

# ohshitgorillas's QMK Shared Code

Code shared by every one of my keymaps that has a Leader key or OS detection.

A keymap named `ohshitgorillas` gets this directory automatically. Any other
keymap (`qwerty`, `engram`, `hhkb`, `osg_h60`) joins with one line in its `rules.mk`:

```make
USER_NAME := ohshitgorillas
```

## Features

### OS detection

`process_detected_host_os_user` runs once the host OS is known. A keymap picks
one of two behaviors in its `config.h`:

- **default**: macOS/iOS uses layer 0 as the base layer, everything else layer 1.
  For keymaps with a base layer per OS (the 60% layout, the Planck).
- **`#define OSG_OS_SWAP_ALT_GUI`**: one base layer written with macOS mods;
  any other host swaps Alt and GUI. For the traditional layouts (`ohshitgorillas` on
  `60_hhkb` and `tkl_f13_ansi`, and `hhkb`).

### Leader sequences

`leader_end_user`, the same set on every board:

| Sequence | Does |
|----------|------|
| `x c` + delimiter | xcase with any delimiter, Shift and/or Opt held or one-shot before it |
| `s c`, `k c`, `c c` | snake_case, kebab-case, camelCase |
| `s m` | toggle spongemock |
| `a c` | toggle autocorrect (only where autocorrect is built in) |
| `c a d` | Claude Code: `/clear`, Enter, `/cad-next`, Enter |
| `m e`, `i p`, `p e m`, `w e m`, `p p h`, `w p h`, `a d d r` | personal info from `secrets.h` |

The sequences need the `ohshitgorillas/xcase` and `ohshitgorillas/spongemock`
modules in the keymap's `keymap.json`.

## Structure

- `ohshitgorillas.c` - both hooks
- `ohshitgorillas.h` - header for keymaps to include
- `secrets.h` - personal strings for the Leader macros; ignored by git, so it
  exists only on my machine. It defines `IP_SUBNET`, `PERSONAL_EMAIL`,
  `WORK_EMAIL`, `PERSONAL_PHONE`, `WORK_PHONE` and `PERSONAL_ADDRESS`.
- `autocorrect_data.h` - the one autocorrect dictionary, for every keymap built
  with autocorrect. Regenerate it with
  `qmk generate-autocorrect-data autocorrect.txt -o users/ohshitgorillas/autocorrect_data.h`
- `rules.mk` - adds `ohshitgorillas.c` to the build

## License

Copyright 2025 ohshitgorillas

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program. If not, see <http://www.gnu.org/licenses/>.

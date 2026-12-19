# OSGPlanck Engram

An [Engram 2.0](https://github.com/binarybottle/engram) keymap for my Planck rev7, on the same
`ortho_4x12_2u_right` layout as the [QWERTY keymap](../ohshitgorillas/).

Build it from the QMK checkout:

    qmk compile -kb planck/rev7 -km engram

## Base

    Esc   B   Y   O   U   '(  ")  L   D   W   V   Z
    Cmd   C   I   E   A   ,;  .:  H   T   S   N   Q
    Shift G   X   J   K   -_  ?!  R   M   F   P   Shift
    Ctrl  Opt Tab Lwr Bsp Ent Space   Rse Fn  §   Leader

- Home row mods: Ctrl, Cmd, Opt, Shift on C I E A, mirrored on H T S N.
- The six keys in the middle carry Engram's Shift pairs, not the US ones.
  With Ctrl, Opt or Cmd also held, a key goes out as it is, for shortcuts.
- Double tap left Shift for Caps Word.
- § is `KC_NUBS`, which the host maps to Compose.

## Lower

         \   /   {   }   ~   `   7   8   9   =   |
         #   $   [   ]           4   5   6   +   @
         &   %   <   >       ^   1   2   3   *
                                     0

`,` `.` and `-` come through from the base layer. 0 is on the Raise key.

## Raise

             PrtSc ScrLk Pause       Home Up  End  PgUp
         Ctl Cmd   Opt   Sft         Left Dn  Rght PgDn
         Mute V-   V+
                   Caps        Del

On macOS, Print Screen, Scroll Lock and Pause send the screenshot shortcuts
Cmd+Shift+3, 4 and 5. Any other host gets the keys themselves. Caps Lock is on
Tab, Delete on Backspace.

## Fn

                                     F1  F2  F3  F4
         Ctl Cmd Opt Sft             F5  F6  F7  F8
                                     F9  F10 F11 F12

Fn+Backspace deletes the word before the cursor and Fn+Raise+Backspace the
word after it: Opt+Backspace and Opt+Delete on macOS, Ctrl+ on any other host.

## Other hosts

The keymap is written with macOS mods. On any host that is not macOS or iOS,
Ctrl and GUI swap: Cmd becomes Ctrl, Ctrl becomes Win, Opt is Alt.

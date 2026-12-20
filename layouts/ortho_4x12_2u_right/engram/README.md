# oh shit, gorillas!'s Engram 2.0 Adaptation

An [Engram 2.0](https://github.com/binarybottle/engram)-inspired keymap for my Planck rev7, on the same `ortho_4x12_2u_right` layout as my [QWERTY keymap](../qwerty/).

Engram, in short, is optimized to reduce lateral movement of the fingers while providing better access to frequently-used symbols like punctuation. I found the concept intriguing and decided to try it out on a 12x4 ortholinear keyboard to minimize interference with typing on staggered QWERTY.

## Adaptation Philosophy

The Engram 2.0 layout is optimized for ≥60% keyboards, so adopting it to 40%, in particular distributing the symbols and modifiers, took significant effort and test-driving. This solution, as with so many, is highly personalized.

This particular variant is optimized for use with macOS, however, it's also OS aware ("Other hosts").

## Base

    Esc   B    Y    O    U    '(   ")   L   D    W     V    Z
    Cmd   C    I    E    A    ,;   .:   H   T    S     N    Q
    Shft  G    X    J    K    -_   ?!   R   M    F     P    Shft
    Ctrl  Opt  Tab  Lwr  Bsp  Ent   Space   Rse  Extn  Opt  Ctrl

The base layer uses Engram's layout to distribute the alphas and punctuation, with the latter found in the center columns. The modifier layout is mostly my own:
- One Command key, on the leftmost home-row position. This is inspired by the HHKB placement of Ctrl here.
- Shift keys are in their standard positions; I have tried nearly every form of alternative shifting at least briefly, but none work for me.
- Ctrl and Opt are found in both bottom-row corners.

The thumbs take on several critical features: the left thumb is responsible for Tab, Backspace, Enter, and triggering the Lower layer; the right thumb has the Spacebar plus the Raise and Extend layer keys.

### OS Awareness

The keymap is written with macOS mods in mind. On any host that is not macOS or iOS, Cmd becomes Ctrl and Ctrl becomes Win (Opt and Alt already share a keycode) throughout all layers. This makes the base layer:

    Esc   B    Y    O    U    '(   ")   L   D    W     V    Z
    Ctrl  C    I    E    A    ,;   .:   H   T    S     N    Q
    Shft  G    X    J    K    -_   ?!   R   M    F     P    Shft
    Win   Alt  Tab  Lwr  Bsp  Ent   Space   Rse  Extn  Alt  Win


## Lower

This is the number and symbols layer. The Engram layout, as written, is silent on how such a layer should work beyond its core philosophy that the most common characters are focused around the middle fingers' home positions. This is my best attempt to adapt that philosophy.

         &   $   {   }   ^   `   7   8   9   \   |
         =   *   [   ]   ,   .   4   5   6   /   ~
         @   #   <   >   -   +   1   2   3   %
               [LWR]                 0

- Numbers are arranged numpad-style under the right hand, using Raise as 0.
- `,`, `.`, and `-` come through from the Base layer.
- Under the left hand's middle and index fingers are the bracket pairs `[]`, `{}`, and `<>`.

## Raise

This is the navigation layer; it also contains a few miscellaneous things like Caps Lock and the Print Screen functions.

         Ldr  PrtSc ScrLk Pause       Home Up  End  PgUp
    Cmd  Opt  Ctrl  Shft              Left Dn  Rght PgDn
         Mute V-    V+    §
               Caps             Del         [RSE]

- Most navigation can be done with the right hand only.
- K maps to `KC_NUBS` which sends § through [Karabiner-Elements](https://karabiner-elements.pqrs.org/), which in turn triggers [Compose](https://github.com/ohshitgorillas/compose) on my system.
- B maps to the Leader key.
- Backspace maps to Delete.
- Tab maps to Caps Lock, which also engages the LEDs to white.
- Print Screen, Scroll Lock, and Pause/Break map to the macOS screenshot functions aka ⌘+⇧+3,4,5, respectively.
- G, X, J map to mute, volume down, and volume up, respectively.

## Extend

This layer holds the F-keys.

                                     F1  F2  F3  F4
    Cmd  Ctl Opt Shft                F5  F6  F7  F8
                                     F9  F10 F11 F12

Extend+Backspace also deletes the word before the cursor and Extend+Raise+Backspace the word after it: Opt+Backspace and Opt+Delete on macOS, Ctrl+ on any other host.

Extend+Raise with either Print Screen, Scroll Lock, or Pause/Break bypasses the macOS screenshot functions and sends the original keycode.

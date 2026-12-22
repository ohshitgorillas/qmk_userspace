# oh shit, gorillas!'s Engram 2.0 Adaptation

An [Engram 2.0](https://github.com/binarybottle/engram)-inspired keymap for my Planck rev7, on the same `ortho_4x12_2u_right` layout as my defunct [QWERTY keymap](../qwerty/).

Engram, in short, is optimized to reduce lateral movement of the fingers while providing better access to frequently-used symbols like punctuation. I found the concept intriguing in spite of its depreciated status and decided to try it out on my 12x4 ortholinear keyboard to minimize interference with typing on staggered QWERTY.

## Adaptation

The Engram 2.0 layout is optimized for ≥60% keyboards, so adopting it to 40%, in particular distributing the symbols and modifiers, took significant effort and test-driving that is still underway.

This solution, as with so many at this size, is highly personalized. I, for example, do not tolerate misfires of tap-hold or other such features; if a mistake is made, I want it to be because I made a mistake, not because my keyboard failed to interpret me, or I wasn't fast enough. I therefore tend to avoid solutions that require fine-tuning of a timing term such as home-row modifiers, combining shift/enter, or most forms of alternative shifting. 

This layout only uses one timing term: the lower right-most key is Caps Word when tapped once, and Caps Lock when tapped twice.

Rather than having mods like Ctrl on both sides, I opted for Callum-style one-shot mods under Raise. 

This particular variant is optimized for use with macOS, however, it's also OS aware: Cmd goes to Ctrl and Ctrl to Win (Alt and Opt already share a keycode) when plugged into a non-Apple host.

## Base

![Engram base layer](engram-base.png)

The base layer uses Engram's layout to distribute the alphas and punctuation, with the latter found in the center columns. The modifier layout is mostly my own:
- One Command key, on the leftmost home-row position. This is inspired by the HHKB placement of Ctrl here.
- Ctrl and Opt are found in the bottom-left corner only; on the right, modifiers come from the one-shot keys on Raise and Extend.
- The bottom-right corner holds Compose (§ through [Karabiner-Elements](https://karabiner-elements.pqrs.org/), which triggers [Compose](https://github.com/ohshitgorillas/compose) on my system) and Caps: one tap toggles zCaps Word, two taps Caps Lock, which also lights the LEDs white. While Caps Lock is on, one tap turns it off. After Leader, x, c it is the xcase delimiter Caps Lock instead, which toggles Caps Lock at each space.

The thumbs take on several critical features: the left thumb is responsible for Tab, Backspace, Enter, and triggering the Lower layer; the right thumb has the Spacebar plus the Raise and Extend layer keys.

Shift+Backspace deletes the word before the cursor. All the delete keys follow one rule, where Raise deletes forward and Shift takes a whole word:

| | Character | Word |
|---|---|---|
| Back | Backspace | Shift+Backspace |
| Forward | Raise+Backspace | Raise+Shift+Backspace |

The word versions send Opt+Backspace and Opt+Delete on macOS, Ctrl+Backspace and Ctrl+Delete elsewhere. Either Shift key works, and so does the one-shot Shift on Raise.


## Lower

This is the number and symbols layer. The Engram layout, as written, is silent on how such a layer should work beyond its core philosophy that the most common characters are focused around the middle fingers' home positions. This is my best attempt to adapt that philosophy.

![Engram Lower layer](engram-lower.png)

- Numbers are arranged numpad-style under the right hand, using Raise as 0.
- `,`, `.`, and `-` come through from the Base layer.
- Compose becomes Leader.
- Under the left hand's middle and index fingers are the bracket pairs `[]`, `{}`, and `<>`.

## Raise

This is the navigation layer; it also holds the one-shot modifiers and editing keys.

![Engram Raise layer](engram-raise.png)

- Most navigation can be done with the right hand only.
- Backspace is Delete, and with Shift it deletes the word after the cursor.
- B, Y, O, U map to Undo, Cut, Copy, and Paste, the same order as Z, X, C, V on QWERTY. Shift+Undo is Redo (Cmd+Shift+Z on macOS, Ctrl+Shift+Z elsewhere).
- J and K select the current line and word, respectively, using [Pascal Getreuer's Select Word module](https://getreuer.info/posts/keyboards/select-word/index.html).
- R, M, F outdent, comment out, and indent the current line or selection: Cmd+[, Cmd+/, and Cmd+] on macOS, Ctrl+[, Ctrl+/, and Ctrl+] elsewhere. These are the shortcuts in most code editors; outside one, they do other things, such as Back and Forward in a browser.
- A is the app switcher (Cmd+Tab), using [Dave Thompson's Switcher module](https://github.com/dave-thompson/qmk-modules/tree/main/switcher): each tap moves to the next app, the arrows move through the switcher too, and letting go of Raise opens the highlighted app.

## Extend

This layer holds the F-keys, plus volume and the Print Screen functions.

![Engram Extend layer](engram-extend.png)

- Print Screen, Scroll Lock, and Pause/Break (Y, O, U) map to the macOS screenshot functions aka ⌘+⇧+3,4,5, respectively.
- X, J, K map to mute, volume down, and volume up, respectively.
- The one-shot modifiers sit on the home row as on Raise, plus a one-shot Hyper on A.
- Backspace maps to Delete here too, but Shift doesn't change it, so Extend+Shift+Backspace is a real Shift+Delete for Windows and Linux.
- B locks Lower or Raise, using my [Gorilla Layers module](https://github.com/ohshitgorillas/qmk-gorilla-layers). Extend+B, then tap Lower or Raise, and that layer stays on. While it's locked, holding its key shows the base layer, so Extend+B, Lower, H, Lower+H types `4h`. Extend+B again unlocks. With Raise locked, holding Extend gives Extend+Raise, as holding both does, and a tap of Raise opens the app highlighted in the app switcher. It uses no timing either: the lock waits for the next key, however long that takes.

Extend+Raise with either Print Screen, Scroll Lock, or Pause/Break bypasses the macOS screenshot functions and sends the original keycode.

Holding Extend and Raise together keeps the one-shot Hyper on A:

![Engram Extend+Raise layer](engram-extend-raise.png)

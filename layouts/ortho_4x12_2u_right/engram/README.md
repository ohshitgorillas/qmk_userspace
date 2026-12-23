# oh shit, gorillas!'s Engram 2.0 Adaptation

An [Engram 2.0](https://github.com/binarybottle/engram)-inspired keymap for my Planck rev7, on the same `ortho_4x12_2u_right` layout as my defunct [QWERTY keymap](../qwerty/).

Engram, in short, is optimized to reduce lateral movement of the fingers while providing better access to frequently-used symbols like punctuation. I found the concept intriguing in spite of its depreciated status and decided to try it out on my 12x4 ortholinear keyboard to minimize interference with typing on staggered QWERTY.

## Adaptation

The Engram 2.0 layout is optimized for ≥60% keyboards, so adopting it to 40%, in particular distributing the symbols and modifiers, took significant effort and test-driving that is still underway.

This solution, as with so many at this size, is highly personalized. I, for example, do not tolerate misfires of tap-hold or other such features; if a mistake is made, I want it to be because I made a mistake, not because my keyboard failed to interpret me, or I wasn't fast enough. I therefore tend to avoid solutions that require fine-tuning of a timing term such as home-row modifiers, combining shift/enter, or most forms of alternative shifting. 

This layout only uses two timing terms: the lower right-most key is Caps Word when tapped once, Caps Message when tapped twice, and Caps Lock when tapped three times; and `'`, `"`, `,` and `.` held for 350 ms type "lmfao", "rofl", "lmao" and "lol".

Rather than having mods like Ctrl on both sides, I opted for Callum-style one-shot mods under Nav. 

This particular variant is optimized for use with macOS, however, it's also OS aware: Cmd goes to Ctrl and Ctrl to Win (Alt and Opt already share a keycode) when plugged into a non-Apple host.

## Base

![Engram base layer](engram-base.png)

The base layer uses Engram's layout to distribute the alphas and punctuation, with the latter found in the center columns. The modifier layout is mostly my own:
- One Command key, on the leftmost home-row position. This is inspired by the HHKB placement of Ctrl here.
- Ctrl and Opt are found in the bottom-left corner only; on the right, modifiers come from the one-shot keys on Nav.
- The bottom-right corner holds Compose (§ through [Karabiner-Elements](https://karabiner-elements.pqrs.org/), which triggers [Compose](https://github.com/ohshitgorillas/compose) on my system) and Caps: one tap toggles Caps Word, two taps turn on Caps Message, which is Caps Lock until I press Enter, using my [Caps Message module](https://github.com/ohshitgorillas/qmk-caps-message), and three taps turn on Caps Lock. The LEDs light white for Caps Lock, at two-thirds brightness for Caps Message, and stay off for Caps Word. While Caps Message or Caps Lock is on, one tap turns it off. After Leader, x, c it is the xcase delimiter Caps Lock instead, which toggles Caps Lock at each space.

The thumbs take on several critical features: the left thumb is responsible for Tab, Backspace, Enter, and triggering the Num layer; the right thumb has the Spacebar plus the Nav and Fn layer keys.

Holding `'` for 350 ms types "lmfao", `"` types "rofl", `,` types "lmao", and `.` types "lol"; with Shift held too they come out in capitals. A tap types the key as before, or with Shift its pair (`(`, `)`, `;` and `:`), on release.

Shift+Backspace deletes the word before the cursor. All the delete keys follow one rule, where Nav deletes forward and Shift takes a whole word:

| | Character | Word |
|---|---|---|
| Back | Backspace | Shift+Backspace |
| Forward | Nav+Backspace | Nav+Shift+Backspace |

The word versions send Opt+Backspace and Opt+Delete on macOS, Ctrl+Backspace and Ctrl+Delete elsewhere. Either Shift key works, and so does the one-shot Shift on Nav.


## Num

This is the number and symbols layer. The Engram layout, as written, is silent on how such a layer should work beyond its core philosophy that the most common characters are focused around the middle fingers' home positions. This is my best attempt to adapt that philosophy.

![Engram Num layer](engram-num.png)

- Numbers are arranged numpad-style under the right hand, using Nav as 0.
- `,`, `.`, and `-` come through from the Base layer.
- Compose becomes Leader.
- Under the left hand's middle and index fingers are the bracket pairs `[]`, `{}`, and `<>`.
- Caps locks Num, using my [Gorilla Layers module](https://github.com/ohshitgorillas/qmk-gorilla-layers), as QMK's Layer Lock would: hold Num, tap Caps, and Num stays on. While it's locked, holding Num shows the base layer, Caps included, so Num+Caps, H, Num+H types `4h`. Caps again unlocks. It uses no timing either.

## Nav

This is the navigation layer; it also holds the one-shot modifiers and editing keys.

![Engram Nav layer](engram-nav.png)

- Most navigation can be done with the right hand only.
- L and W go to the start and end of the line, and Shift selects up to it. macOS only scrolls for Home and End, so there they send Cmd+← and Cmd+→; elsewhere they are Home and End.
- Backspace is Delete, and with Shift it deletes the word after the cursor.
- B, Y, O, U map to Undo, Cut, Copy, and Paste, the same order as Z, X, C, V on QWERTY. Shift+Undo is Redo (Cmd+Shift+Z on macOS, Ctrl+Shift+Z elsewhere).
- Z and Q select the current line and word, respectively, using [Pascal Getreuer's Select Word module](https://getreuer.info/posts/keyboards/select-word/index.html).
- R and M outdent and indent the current line or selection, and P comments it out: Cmd+[, Cmd+], and Cmd+/ on macOS, Ctrl+[, Ctrl+], and Ctrl+/ elsewhere. These are the shortcuts in most code editors; outside one, they do other things, such as Back and Forward in a browser.
- A is the app switcher (Cmd+Tab), using [Dave Thompson's Switcher module](https://github.com/dave-thompson/qmk-modules/tree/main/switcher): each tap moves to the next app, the arrows move through the switcher too, and letting go of Nav opens the highlighted app.
- J is the next tab and K the next window of the same app, and Shift goes back. On macOS they send Cmd+Shift+] (with Shift, Cmd+Shift+[) and Cmd+\`. Elsewhere J is Ctrl+Tab; K is for macOS only.
- Caps locks Nav, as it locks Num. With Nav locked, holding Fn still gives Fn, Fn+Caps unlocks, and a tap of Nav opens the app highlighted in the app switcher.

## Fn

This layer holds the F-keys, plus eject, volume and the Print Screen functions.

![Engram Fn layer](engram-fn.png)

- B is Eject, and Y, O, U map to mute, volume down, and volume up, respectively.
- Print Screen, Scroll Lock, and Pause/Break (C, I, E) map to the macOS screenshot functions aka ⌘+⇧+3,4,5, respectively.
- A is a one-shot Hyper, for my go-to-app shortcuts. For any other modifier with an Fn key, take the one-shot from Nav first, then hold Fn.

Holding Nav as well as Fn makes Print Screen, Scroll Lock, and Pause/Break bypass the macOS screenshot functions and send the original keycode.

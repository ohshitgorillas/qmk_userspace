# ohshitgorillas' QMK Userspace

Welcome to my personal userspace for [QMK Firmware](https://qmk.fm/), where I customize the behavior of my mechanical keyboards. This repository contains all the code for my keyboard layouts and custom modules.


## 60% WK Keyboards

I use a shared layout for my 60% WK boards. You can find detailed information about the layout [here](layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/).

| | Luminkey LX60 Copper Edition | Alchemy CNC Al.6 | Qwertykeys Neo60 Cu |
| :--- | :---: | :---: | :---: |
| | <img src="layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/lx60.png" alt="Luminkey LX60 Copper Edition" width="240"> | <img src="layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/al6-top.jpg" alt="Alchemy CNC Al.6" width="240"> | <img src="layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/neo60cu.png" alt="Qwertykeys Neo60 Cu" width="240"> |
| **Case** | Green anodized, copper accent | Black, battle-hardened | Purple, copper weight |
| **Keycaps** | British Racing Green (Cherry) | CXA WoB | CXA Sugarplum |
| **Artisan** | KeycapQuarry Gary Green Jasper | — | KeycapQuarry charoite |
| **Switches** | Invokeys Matcha Reserve | Gateron x Sillyworks "SLAY" Type S | BSUN Hutt |
| **Spacebar switch** | Gateron Milky Yellow Pro | Diamond-polished Cherry Black MX1A | WS Heavy Tactile |
| **PCB** | Hotswap | CannonKeys Bastion60, solder | Solder |
| **Plate** | PP | Copper (Geon Venom60 HE) | Aluminum |
| **Mounting** | 45A O-ring | 50A O-ring | Gasket |
| **Foam** | None | None | None |

LX60 photo by Discord user SolidBrain.

### Layout Philosophy & Features

My primary 60% layout is heavily customized for ergonomics and speed, especially for programming and daily use on macOS. An overview is seen below:

![60% base layer](layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/osg60base.png)

- **Caps Lock Layer:** The Caps Lock key serves a dual-function, providing lightning-fast access to a feature-rich function layer for navigation, media keys, and more. Mastering Caps Lock as a tap-hold key for extremely rapid access while eliminating misfires requires the full force of QMK's advanced timing features.
- **Home Row Modifiers:** Modifiers (Ctrl, Opt, Cmd, Shift) are on the home row keys using a tap-hold configuration for reduced hand movement.
- **Leader Key Sequences:** For quick access to applications and typing personal information.

For a deep dive into the implementation and philosophy, see the [60% Layout README](layouts/60_ansi_tsangan_split_bs_rshift/ohshitgorillas/README.md).

## 60% HHKB Keyboards

I also own two HHKB-layout 60% keyboards, an HHKB Professional Classic Type-S and a Geonworks Frog Mini. Both run on Cipulot EC60X SE PCBs and share one keymap, [ohshitgorillas](layouts/60_hhkb/ohshitgorillas/).

| HHKB Professional Classic Type-S | Geonworks Frog Mini |
| :---: | :---: |
| ![HHKB Professional Classic Type-S](layouts/60_hhkb/ohshitgorillas/hhkb.jpg) | ![Geonworks Frog Mini](layouts/60_hhkb/ohshitgorillas/frogmini.jpg) |
| Charcoal | Black |
| FKcaps URSA R2 | GMK MTNU WoB |
| Topre Type-S (stock)<br>Hand-lubed stabilizers | Dynacap black housings and sliders<br>0.5 mm silicone silencing rings<br>Medium-weight domes |
| Cipulot EC60X SE PCB w/ Pro 3 daughterboard kit | Cipulot EC60X SE PCB |
| Integrated ABS | Alu plate (custom, Hype Keyboards) |

The base layer is stock HHKB, except that double-tapping Fn types the Compose key. The Fn layer is a modified version of the stock HHKB Fn layer:

![HHKB Fn layer](layouts/60_hhkb/ohshitgorillas/fn_macos.png)

## Planck rev7 40%

I also have a Planck for a 40% ortholinear typing experience.

![Planck rev7](layouts/ortho_4x12_2u_right/qwerty/planck.jpg)

You can find the layout for it [here](layouts/ortho_4x12_2u_right/qwerty/) and a review [here](layouts/ortho_4x12_2u_right/qwerty/review.md). There is also an [Engram 2.0 keymap](layouts/ortho_4x12_2u_right/engram/) for it.

## QMK Community Modules

I've written several community modules that can be easily added to your own QMK userspace. You can find them all [here](modules/ohshitgorillas/).

- **[xcase](https://github.com/ohshitgorillas/qmk-xcase):** A module for easily typing in `snake_case`, `camelCase`, `kebab-case`, or even with/custom/delimiters.
- **[spOngEmoCk](https://github.com/ohshitgorillas/qmk-spongemock):** A module that randomly capitalizes letters as you type lIkE iN thE spONgeBob mOckiNG mEmE.
- **[BadKeys](modules/ohshitgorillas/badkeys/README.md):** Train yourself against using certain keys by having your keyboard play a sound when you press them.

## Other Tools

- **[Autocorrect](autocorrect):** A custom autocorrect library with a personal dictionary. Unlike most autocorrect solutions that focus on misspelling, this one is focused instead on common mechanical typing errors—transposed letters, doubled characters, and other fat-finger mistakes.

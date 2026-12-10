# Task: tkl-fn-layer

## What shipped

- The TKL (tradansi, tkl_f13_ansi on the EC TKL X) Fn layer now follows the HHKB, as the owner decided: Caps Word on a double tap of Left Shift; Fn+Q Leader (Fn+` kept); Fn+W/E select word and line (getreuer/select_word); Fn+A/S/D macOS screenshots; Fn+F one-shot Hyper; Fn+Esc enters the bootloader only on exactly three taps. The media keys moved from A/S/D/F to Z/X/C/V, the Frog Mini's arrangement. Verified by a clean build of cipulot/ec_tkl_x:tradansi and by c2json, which places each Fn keycode on the intended physical key. Not yet flashed.

## Commits

| Task | Commit | Description |
| --- | --- | --- |
| 1 | 39d8a07e3bb6945a94a516bd8658e231a2bbe65d | feat(tkl_f13_ansi): tradansi Fn layer brought in line with the HHKB |

## Files

### Task 1: tkl-fn-layer

- **Files:** layouts/tkl_f13_ansi/tradansi/config.h, layouts/tkl_f13_ansi/tradansi/keymap.c, layouts/tkl_f13_ansi/tradansi/keymap.json, layouts/tkl_f13_ansi/tradansi/rules.mk

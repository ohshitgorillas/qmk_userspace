#pragma once

// 7u HHKB bottom row: right GUI on 4B, right Alt on 4C (see ../tradhhkb/keymap.c)
#define TRADHHKB_BOTTOM_ROW_7U

// this keymap has its own layers; the shared tradhhkb code supplies the rest
#define TRADHHKB_NO_LAYERS

// longest gap between presses, in ms, for the Fn double tap and the Esc triple tap
#define FROGEC_TAP_WINDOW 250

// how long Fn+G waits for its letter, in ms
#define FROGEC_GOTO_TIMEOUT 2000

// everything else as on the HHKB Pro Classic build
#include "../tradhhkb/config.h"

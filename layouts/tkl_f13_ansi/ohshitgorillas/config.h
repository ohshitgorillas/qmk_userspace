#pragma once

// OS awareness: one base layer, Alt and GUI swapped off macOS/iOS
// (see users/ohshitgorillas/ohshitgorillas.c)
#define OSG_OS_SWAP_ALT_GUI

// on macOS/iOS, Print Screen, Scroll Lock and Pause send Cmd+Shift+3, 4 and 5;
// with Fn they are themselves
#define OSG_MAC_SCREENSHOT_KEYS

// caps word: double tap Left Shift
#define DOUBLE_TAP_SHIFT_TURNS_ON_CAPS_WORD

// leader: waits for the first key; the sequences are the userspace's
#define LEADER_NO_TIMEOUT
#define LEADER_TIMEOUT 400

// VIA opens on this board's layout options (Cipulot's VIA definition, last option
// in the low bits): bottom row 6.25U (5); F13, unified backspace and shifts, ANSI (0)
#define VIA_EEPROM_LAYOUT_OPTIONS_DEFAULT 0x05

// two layers
#define LAYER_STATE_8BIT

// no locking Caps Lock switch
#undef LOCKING_SUPPORT_ENABLE
#undef LOCKING_RESYNC_ENABLE

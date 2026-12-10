#pragma once

// OS awareness: one base layer, Alt and GUI swapped off macOS/iOS
// (see users/ohshitgorillas/ohshitgorillas.c)
#define OSG_OS_SWAP_ALT_GUI

// caps word: double tap Left Shift
#define DOUBLE_TAP_SHIFT_TURNS_ON_CAPS_WORD

// leader: waits for the first key; the sequences are the userspace's
#define LEADER_NO_TIMEOUT
#define LEADER_TIMEOUT 400

// two layers
#define LAYER_STATE_8BIT

// no locking Caps Lock switch
#undef LOCKING_SUPPORT_ENABLE
#undef LOCKING_RESYNC_ENABLE

// Callum mods: one-shot modifiers with no timers.
//
// Tap one and it stays down for the next key, then lets go. Hold one and it
// is a plain modifier for as long as it is held. Tap several and they stack.
// Tap one a second time to cancel it.
//
// Layer keys and the plain modifier keys do not use up a waiting mod.
#pragma once

#include "quantum.h"

enum callum_keycodes {
    CM_CMD = SAFE_RANGE,  // Cmd; Ctrl on a host that is not macOS
    CM_OPT,               // Opt / Alt
    CM_CTL,               // Ctrl; Win on a host that is not macOS
    CM_SFT,               // Shift
    CM_HYPR,              // Ctrl+Opt+Cmd+Shift: "go to app" via Karabiner-Elements
    CALLUM_SAFE_RANGE,    // a keymap's own keycodes start here
};

// Call first from the keymap's key handling. Returns false for a Callum key.
bool process_callum(uint16_t keycode, keyrecord_t *record);

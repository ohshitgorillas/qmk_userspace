#pragma once

#include "quantum.h"

// A keymap's own key handling, called first by process_record_user; false ends
// the key's processing. Weak: a keymap defines it only if it needs it.
bool process_record_keymap(uint16_t keycode, keyrecord_t *record);

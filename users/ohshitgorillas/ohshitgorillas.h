#pragma once

#include "quantum.h"

// A keymap's own key handling, called first by process_record_user; false ends
// the key's processing. Weak: a keymap defines it only if it needs it.
bool process_record_keymap(uint16_t keycode, keyrecord_t *record);

#ifdef LEADER_ENABLE
// Told how each Leader sequence ended: matched is true when it was one of the
// shared list. Weak: a keymap defines it only if it needs it.
void leader_end_keymap(bool matched);
#endif

#ifdef OS_DETECTION_ENABLE
// True when plugged into macOS or iOS; false for any other host, and until
// the host has been detected
bool host_is_apple(void);
#endif

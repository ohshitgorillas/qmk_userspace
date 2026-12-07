#include "ohshitgorillas.h"

// OS awareness
// A keymap picks one of two behaviors in its config.h:
//   default                 macOS/iOS uses layer 0, everything else layer 1
//   OSG_OS_SWAP_ALT_GUI     one base layer written with macOS mods (Opt | Cmd);
//                           any other host swaps Alt and GUI (Win | Alt)
#ifdef OS_DETECTION_ENABLE
bool process_detected_host_os_user(os_variant_t detected_os) {
    bool apple = detected_os == OS_MACOS || detected_os == OS_IOS;
#    ifdef OSG_OS_SWAP_ALT_GUI
    keymap_config.swap_lalt_lgui = !apple;
    keymap_config.swap_ralt_rgui = !apple;
#    else
    set_single_persistent_default_layer(apple ? 0 : 1);
#    endif
    return true;
}
#endif


#ifdef LEADER_ENABLE
#include "secrets.h"
#include "xcase.h"
#include "spongemock.h"

// Leader sequences
extern uint16_t leader_sequence[];
extern uint8_t  leader_sequence_size;

// Is this a key that only switches layers?
static bool is_layer_key(uint16_t keycode) {
    return IS_QK_TAP_DANCE(keycode) ||
           IS_QK_MOMENTARY(keycode) ||
           IS_QK_TOGGLE_LAYER(keycode) ||
           IS_QK_ONE_SHOT_LAYER(keycode) ||
           IS_QK_LAYER_MOD(keycode) ||
           IS_QK_LAYER_TAP_TOGGLE(keycode) ||
           IS_QK_TO(keycode) ||
           IS_QK_DEF_LAYER(keycode) ||
           IS_QK_PERSISTENT_DEF_LAYER(keycode)
#ifdef TRI_LAYER_ENABLE
           || keycode == QK_TRI_LAYER_LOWER || keycode == QK_TRI_LAYER_UPPER
#endif
           ;
}

// The leader records every key pressed, Fn included: process_tap_dance runs
// before process_leader and lets the press through. Leader, x, c, Fn+Tab is
// stored as X, C, TD(TD_FN), KC_CAPS. Drop the layer keys so a sequence
// holds only the keys the layers produced.
static void strip_layer_keys(void) {
    uint8_t kept = 0;
    for (uint8_t i = 0; i < leader_sequence_size; i++) {
        if (!is_layer_key(leader_sequence[i])) {
            leader_sequence[kept++] = leader_sequence[i];
        }
    }
    for (uint8_t i = kept; i < leader_sequence_size; i++) {
        leader_sequence[i] = KC_NO;
    }
    leader_sequence_size = kept;
}

void leader_end_user(void) {
    strip_layer_keys();

    // Dynamic xcase function:
    // Allows any character, including double-modified macOS keys, to be a delimiter
    if (leader_sequence[0] == KC_X && leader_sequence[1] == KC_C) {

        // Check for Leader + x + c
        uint8_t index = 2;  // Start looking at the 3rd key
        uint16_t mods = 0;  // Store modifiers found in the sequence

        // Loop to consume up to 2 modifiers (Shift and/or Alt/Opt)
        // We limit to 2 iterations to prevent running off the end of the buffer
        for (uint8_t i = 0; i < 2; i++) {
            uint16_t key = leader_sequence[index];

            switch (key) {
                case KC_LSFT:
                case KC_RSFT:
                case OS_LSFT:
                case OS_RSFT:
                    mods |= QK_LSFT;
                    index++;
                    break;
                case KC_LALT:
                case KC_RALT:
                case OS_LALT:
                case OS_RALT:
                    mods |= QK_LALT;
                    index++;
                    break;
                default:
                    // Found a non-modifier key, stop looking
                    break;
            }
        }

        // The key at the current index is our base delimiter (e.g., KC_K)
        uint16_t raw_delimiter = leader_sequence[index];

        // Ensure we actually have a key (and didn't just type "LEADER X C Shift")
        if (raw_delimiter != KC_NO) {
            // Combine the base key with the accumulated modifiers
            // e.g., KC_K | QK_LSFT | QK_LALT -> Shift+Opt+K ()
            enable_xcase_with(raw_delimiter | mods);
        }
    }

    // personal info macros
    else if (leader_sequence_two_keys(KC_M, KC_E)) { SEND_STRING("ohshitgorillas"); }
    else if (leader_sequence_two_keys(KC_I, KC_P)) { SEND_STRING(IP_SUBNET); }
    else if (leader_sequence_three_keys(KC_P, KC_E, KC_M)) { SEND_STRING(PERSONAL_EMAIL); }
    else if (leader_sequence_three_keys(KC_W, KC_E, KC_M)) { SEND_STRING(WORK_EMAIL); }
    else if (leader_sequence_three_keys(KC_P, KC_P, KC_H)) { SEND_STRING(PERSONAL_PHONE); }
    else if (leader_sequence_three_keys(KC_W, KC_P, KC_H)) { SEND_STRING(WORK_PHONE); }
    else if (leader_sequence_four_keys(KC_A, KC_D, KC_D, KC_R)) { SEND_STRING(PERSONAL_ADDRESS); }

    // meme features
    else if (leader_sequence_two_keys(KC_S, KC_M)) { toggle_spongemock(); }

    // xcase toggles
    else if (leader_sequence_two_keys(KC_S, KC_C)) { enable_xcase_with(KC_UNDS); }
    else if (leader_sequence_two_keys(KC_K, KC_C)) { enable_xcase_with(KC_MINS); }
    else if (leader_sequence_two_keys(KC_C, KC_C)) { enable_xcase_with(KC_LSFT); }

#ifdef AUTOCORRECT_ENABLE
    // autocorrect toggle
    else if (leader_sequence_two_keys(KC_A, KC_C)) { autocorrect_toggle(); }
#endif
}
#endif

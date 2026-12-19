#include "ohshitgorillas.h"

// OS awareness
// A keymap picks one of three behaviors in its config.h:
//   default                 macOS/iOS uses layer 0, everything else layer 1
//   OSG_OS_SWAP_ALT_GUI     one base layer written with macOS mods (Opt | Cmd);
//                           any other host swaps Alt and GUI (Win | Alt)
//   OSG_OS_SWAP_CTL_GUI     one base layer written with macOS mods; any other
//                           host swaps Ctrl and GUI (Cmd is Ctrl, Ctrl is Win)
#ifdef OS_DETECTION_ENABLE
bool process_detected_host_os_user(os_variant_t detected_os) {
    bool apple = detected_os == OS_MACOS || detected_os == OS_IOS;
#    ifdef OSG_OS_SWAP_ALT_GUI
    keymap_config.swap_lalt_lgui = !apple;
    keymap_config.swap_ralt_rgui = !apple;
#    elif defined(OSG_OS_SWAP_CTL_GUI)
    keymap_config.swap_lctl_lgui = !apple;
    keymap_config.swap_rctl_rgui = !apple;
#    else
    set_single_persistent_default_layer(apple ? 0 : 1);
#    endif
    return true;
}

// OSG_MAC_SCREENSHOT_KEYS (a keymap's config.h): on a macOS/iOS host, Print
// Screen, Scroll Lock and Pause send the screenshot shortcuts Cmd+Shift+3, 4
// and 5 (macOS reads the keys themselves as F13, F14 and F15). Any other host,
// or one not yet detected, gets the keys as they are. So does a macOS/iOS host
// while a layer above the base is on: Fn+Print Screen is Print Screen, for a
// VM or a remote session.
// Only the press is taken. The release always goes through: releasing a key
// the host never saw pressed does nothing, and a key pressed under Fn is still
// released if Fn comes up first.
// Returns false when it has handled the key.
#    ifdef OSG_MAC_SCREENSHOT_KEYS
static bool process_mac_screenshot_key(uint16_t keycode, keyrecord_t *record) {
    uint16_t shortcut;
    switch (keycode) {
        case KC_PSCR: shortcut = LSG(KC_3); break;  // whole screen
        case KC_SCRL: shortcut = LSG(KC_4); break;  // selection
        case KC_PAUS: shortcut = LSG(KC_5); break;  // screenshot toolbar
        default: return true;
    }
    os_variant_t os = detected_host_os();
    if (os != OS_MACOS && os != OS_IOS) {
        return true;
    }
    if (!record->event.pressed || (layer_state & ~default_layer_state & ~(layer_state_t)1)) {
        return true;
    }
    tap_code16(shortcut);
    return false;
}
#    endif
#endif

#if defined(OS_DETECTION_ENABLE) && defined(OSG_MAC_SCREENSHOT_KEYS)
#    define OSG_SCREENSHOT_KEYS_ACTIVE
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

// The Shift or Alt/Opt a dynamic xcase delimiter is typed with, as keycode
// mod bits; 0 for any other key
static uint16_t delimiter_mod(uint16_t keycode) {
    switch (keycode) {
        case KC_LSFT:
        case KC_RSFT:
        case OS_LSFT:
        case OS_RSFT:
            return QK_LSFT;
        case KC_LALT:
        case KC_RALT:
        case OS_LALT:
        case OS_RALT:
            return QK_LALT;
    }
    return 0;
}

// How many keys the sequence holds, layer keys left out, if it starts with
// x, c (the dynamic xcase sequence); 0 if it does not
static uint8_t xcase_sequence_keys(void) {
    uint8_t keys = 0;
    for (uint8_t i = 0; i < leader_sequence_size; i++) {
        uint16_t keycode = leader_sequence[i];
        if (is_layer_key(keycode)) {
            continue;
        }
        if ((keys == 0 && keycode != KC_X) || (keys == 1 && keycode != KC_C)) {
            return 0;
        }
        keys++;
    }
    return keys >= 2 ? keys : 0;
}

// Leader, x, c ends the moment the delimiter's key is pressed: the first key
// after x, c that is not Shift, Alt/Opt or a layer key
bool leader_add_user(uint16_t keycode) {
    return xcase_sequence_keys() > 2 && !is_layer_key(keycode) && !delimiter_mod(keycode);
}

// Leader, x, c has no timeout: it waits for the delimiter however long it takes
void housekeeping_task_user(void) {
    if (leader_sequence_active() && xcase_sequence_keys()) {
        leader_reset_timer();
    }
}

// A home-row Shift or Opt held for the delimiter: the leader would store its
// letter (KC_F for LSFT_T(KC_F)), so store the modifier instead
static bool process_leader_mod_tap(uint16_t keycode, keyrecord_t *record) {
#ifndef NO_ACTION_TAPPING
    if (record->event.pressed && leader_sequence_active() && xcase_sequence_keys() &&
        IS_QK_MOD_TAP(keycode) && record->tap.count == 0) {
        uint8_t  mods    = QK_MOD_TAP_GET_MODS(keycode);
        uint16_t mod_key = (mods & MOD_LSFT) ? KC_LSFT : (mods & MOD_LALT) ? KC_LALT : KC_NO;
        if (mod_key != KC_NO) {
            if (!leader_sequence_add(mod_key)) {
                leader_end();  // sequence full: end it, as the leader does
                return true;
            }
            return false;
        }
    }
#endif
    return true;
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
            uint16_t mod = delimiter_mod(leader_sequence[index]);
            if (!mod) {
                break;  // Found a non-modifier key, stop looking
            }
            mods |= mod;
            index++;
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


// A keymap's own key handling: it runs first, and returning false ends the
// key's processing
__attribute__((weak)) bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!process_record_keymap(keycode, record)) {
        return false;
    }
#    ifdef OSG_SCREENSHOT_KEYS_ACTIVE
    if (!process_mac_screenshot_key(keycode, record)) {
        return false;
    }
#    endif
#    ifdef LEADER_ENABLE
    if (!process_leader_mod_tap(keycode, record)) {
        return false;
    }
#    endif
    return true;
}


// Caps Word
// QMK's default shifts `-` to `_` and carries on, the only symbol it treats
// that way. Here a plain `-` types itself and ends Caps Word like any other
// symbol; `_` typed with Shift held still continues the word.
#ifdef CAPS_WORD_ENABLE
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        // Keycodes that continue Caps Word, with shift applied.
        case KC_A ... KC_Z:
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;

        // Keycodes that continue Caps Word, without shifting.
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
            return true;

        // Shift + `-` is `_`, which continues; a bare `-` ends Caps Word.
        case KC_MINS:
            return (get_mods() & MOD_MASK_SHIFT) != 0;

        default:
            return false;
    }
}
#endif

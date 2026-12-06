/*
 * Traditional HHKB keymap
 *
 * Stock HHKB base and Fn layers, plus caps word, leader, compose and
 * autocorrect. Shared by:
 * - Geonworks Frog Mini FMH (builds straight from this layout)
 * - HHKB Pro Classic Type-S on a Cipulot EC60X SE (builds through the adapter
 *   in keyboards/cipulot/ec_60x/keymaps/tradhhkb)
 * - Geonworks Frog Mini EC on a Cipulot EC60X SE (builds through
 *   keyboards/cipulot/ec_60x/keymaps/tradhhkb_frogmini, the same adapter with
 *   a 7u bottom row)
*/

#include "keycodes.h"
#include QMK_KEYBOARD_H
#include "secrets.h"
#include "xcase.h"
#include "spongemock.h"


// OS awareness
// macOS/iOS keeps the stock HHKB mods:  Opt | Cmd | Space | Cmd | Opt
// any other host swaps Alt and GUI:     Win | Alt | Space | Alt | Win
bool process_detected_host_os_user(os_variant_t detected_os) {
    bool apple = detected_os == OS_MACOS || detected_os == OS_IOS;
    keymap_config.swap_lalt_lgui = !apple;
    keymap_config.swap_ralt_rgui = !apple;
    return true;
}


// keymap
// A keymap that includes this file with TRADHHKB_NO_LAYERS set brings its own
// layers and keeps everything else here (keyboards/cipulot/ec_60x/keymaps/frogec).
#ifndef TRADHHKB_NO_LAYERS
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // Traditional HHKB layout
        KC_ESC,  KC_1,    KC_2,    KC_3, KC_4, KC_5, KC_6, KC_7,   KC_8,    KC_9,   KC_0,    KC_MINS, KC_EQL,  KC_BSLS, KC_GRAVE,
        KC_TAB,  KC_Q,    KC_W,    KC_E, KC_R, KC_T, KC_Y, KC_U,   KC_I,    KC_O,   KC_P,    KC_LBRC, KC_RBRC, KC_BSPC,
        KC_LCTL, KC_A,    KC_S,    KC_D, KC_F, KC_G, KC_H, KC_J,   KC_K,    KC_L,   KC_SCLN, KC_QUOT,          KC_ENT,
        KC_LSFT, KC_Z,    KC_X,    KC_C, KC_V, KC_B, KC_N, KC_M,   KC_COMM, KC_DOT, KC_SLSH,          KC_RSFT, MO(1),
        XXXXXXX, KC_LALT, KC_LWIN,                         KC_SPC,                           KC_RWIN, KC_RALT, XXXXXXX
    ),

    [1] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // Traditional HHKB function layer with modifications
        // - Bootloader at Fn+Esc (stock: Power)
        // - Compose at Fn+Q
        // - Leader at Fn+Z
        QK_BOOT, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,   KC_F12,  KC_INS,  KC_DEL,
        KC_CAPS, KC_NUBS, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PSCR, KC_SCRL, KC_PAUS, KC_UP,    XXXXXXX, _______,
        _______, KC_VOLD, KC_VOLU, KC_MUTE, KC_EJCT, XXXXXXX, KC_PAST, KC_PSLS, KC_HOME, KC_PGUP, KC_LEFT, KC_RIGHT,          KC_PENT,
        _______, QK_LEAD, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PPLS, KC_PMNS, KC_END,  KC_PGDN, KC_DOWN,           _______, XXXXXXX,
        XXXXXXX, _______, _______,                                     _______,                            KC_STOP,  _______, XXXXXXX
    ),
};
#endif // TRADHHKB_NO_LAYERS


// Leader sequences
extern uint16_t leader_sequence[];
void leader_end_user(void) {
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
    else if (leader_sequence_three_keys(KC_O, KC_S, KC_G)) { SEND_STRING(PERSONAL_DOMAIN); }
    else if (leader_sequence_four_keys(KC_A, KC_D, KC_D, KC_R)) { SEND_STRING(PERSONAL_ADDRESS); }

    // meme features
    else if (leader_sequence_two_keys(KC_S, KC_M)) { toggle_spongemock(); }

    // go-to app shortcuts (single key)
    else if (leader_sequence_one_key(KC_Q)) { tap_code16(LCG(KC_F23)); }   // WeChat
    else if (leader_sequence_one_key(KC_W)) { tap_code16(LALT(KC_F23)); }  // WhatsApp
    else if (leader_sequence_one_key(KC_T)) { tap_code16(LSFT(KC_F23)); }  // Teams
    else if (leader_sequence_one_key(KC_A)) { tap_code16(LCS(KC_F23)); }   // Safari (Android msgs)
    else if (leader_sequence_one_key(KC_S)) { tap_code16(LGUI(KC_F23)); }  // Signal
    else if (leader_sequence_one_key(KC_D)) { tap_code16(LCA(KC_F23)); }   // Discord
    else if (leader_sequence_one_key(KC_F)) { tap_code(KC_F22); }          // Finder
    else if (leader_sequence_one_key(KC_Z)) { tap_code16(LGUI(KC_F24)); }  // Outlook
    else if (leader_sequence_one_key(KC_X)) { tap_code16(LSFT(KC_F24)); }  // Terminal
    else if (leader_sequence_one_key(KC_C)) { tap_code16(LCTL(KC_F24)); }  // Cursor
    else if (leader_sequence_one_key(KC_B)) { tap_code(KC_F14); }          // Browser
    else if (leader_sequence_one_key(KC_N)) { tap_code(KC_F15); }          // Calculator
    else if (leader_sequence_one_key(KC_M)) { tap_code(KC_F16); }          // Music

    // xcase toggles
    else if (leader_sequence_two_keys(KC_S, KC_C)) { enable_xcase_with(KC_UNDS); }
    else if (leader_sequence_two_keys(KC_K, KC_C)) { enable_xcase_with(KC_MINS); }
    else if (leader_sequence_two_keys(KC_C, KC_C)) { enable_xcase_with(KC_LSFT); }

    // autocorrect toggle
    else if (leader_sequence_two_keys(KC_A, KC_C)) { autocorrect_toggle(); }
}

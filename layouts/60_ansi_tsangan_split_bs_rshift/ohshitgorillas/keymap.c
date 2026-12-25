/*
 * OSG60 keymap
 *
 * This is the keymap for my (ohshitgorillas) 60% WK keyboards, the
 * Luminkey LX60 and the Alchemy CNC Al.6 (CannonKeys Bastion60 PCB).
 *
 * Both use the same configuration:
 * - Split backspace
 * - Split right shift
 * - Tsangan bottom row/7U spacebar
 * - ANSI Enter
*/

#include QMK_KEYBOARD_H


// layers: OS detection (users/ohshitgorillas) makes MAC_BASE or WIN_BASE the
// default layer, so those two must stay 0 and 1
enum layers { MAC_BASE, WIN_BASE, MAC_CAPS, WIN_CAPS, FUNC };


// tap dance functions
enum {
    TD_SELW,  // 2 taps: word, 3 taps: line, shift otherwise
    TD_BOOT,  // exactly 3 taps: bootloader, anything else does nothing
    TD_FN,    // hold: Fn layer, 2 taps: Compose
};

// On each release - unregister shift if it was being held
void td_selw_select_release(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        unregister_code(KC_RSFT);
    }
}

// On finished - handle the tap cases
void sel_word_tap_dance(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        if (state->pressed) {
            register_code(KC_RSFT);
        } else {
            tap_code(KC_RSFT);
        }
    } else if (state->count == 2) {
        select_word_tap('W');
    } else if (state->count == 3) {
        select_word_tap('L');
    }
}

// Fn+Esc: exactly three taps for the bootloader, anything else does nothing
void boot_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 3) {
        reset_keyboard();
    }
}

// Fn: hold for the Fn layer, double tap for Compose
// The dance ends when another key is pressed or the tapping term runs out.
// Held at that point, Fn turns the Fn layer on until it is released.
void fn_finished(tap_dance_state_t *state, void *user_data) {
    if (state->pressed) {
        layer_on(FUNC);
    }
}

// Compose on the release of the second tap, if the dance is still open:
// no other key came in between, and both taps were inside the tapping term
void fn_released(tap_dance_state_t *state, void *user_data) {
    if (state->count == 2 && !state->finished) {
        tap_code(KC_NUBS);
    }
}

void fn_reset(tap_dance_state_t *state, void *user_data) {
    layer_off(FUNC);
}


tap_dance_action_t tap_dance_actions[] = {
    [TD_SELW] = ACTION_TAP_DANCE_FN_ADVANCED_WITH_RELEASE(NULL, td_selw_select_release, sel_word_tap_dance, NULL),
    [TD_BOOT] = ACTION_TAP_DANCE_FN(boot_finished),
    [TD_FN]   = ACTION_TAP_DANCE_FN_ADVANCED_WITH_RELEASE(NULL, fn_released, fn_finished, fn_reset),
};


// Timing functions
// Caps Lock is a very fast layer-tap; everything else is a home row mod
static bool is_caps_layer_tap(uint16_t keycode) {
    return keycode == LT(MAC_CAPS, KC_CAPS) || keycode == LT(WIN_CAPS, KC_CAPS);
}

bool get_hold_on_other_key_press_per_key(uint16_t keycode, keyrecord_t *record) {
    return is_caps_layer_tap(keycode);
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    return is_caps_layer_tap(keycode) ? 50 : 250;
}

bool get_retro_tapping(uint16_t keycode, keyrecord_t *record) {
    return is_caps_layer_tap(keycode);
}


// keymap
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [MAC_BASE] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // macOS main layer
        KC_ESC,               KC_1,         KC_2,         KC_3,         KC_4,         KC_5,   KC_6,   KC_7,         KC_8,         KC_9,         KC_0,            KC_MINS, KC_EQL,  KC_BSLS, KC_GRAVE,
        KC_TAB,               KC_Q,         KC_W,         KC_E,         KC_R,         KC_T,   KC_Y,   KC_U,         KC_I,         KC_O,         KC_P,            KC_LBRC, KC_RBRC, KC_BSPC,
        LT(MAC_CAPS,KC_CAPS), LCTL_T(KC_A), LALT_T(KC_S), LCMD_T(KC_D), LSFT_T(KC_F), KC_G,   KC_H,   RSFT_T(KC_J), RCMD_T(KC_K), ROPT_T(KC_L), RCTL_T(KC_SCLN), KC_QUOT,          KC_ENT,
        KC_LSFT,              KC_Z,         KC_X,         KC_C,         KC_V,         KC_B,   KC_N,   KC_M,         KC_COMM,      KC_DOT,       KC_SLSH,                  KC_RSFT, TD(TD_FN),
        KC_LCTL,              KC_LOPT,      KC_LCMD,                                                  KC_SPC,                                                    KC_RCMD, KC_ROPT, KC_RCTL
    ),

    [WIN_BASE] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // Windows/Linux main layer
        KC_ESC,               KC_1,         KC_2,         KC_3,         KC_4,         KC_5,   KC_6,   KC_7,         KC_8,         KC_9,         KC_0,            KC_MINS, KC_EQL,  KC_BSLS, KC_GRAVE,
        KC_TAB,               KC_Q,         KC_W,         KC_E,         KC_R,         KC_T,   KC_Y,   KC_U,         KC_I,         KC_O,         KC_P,            KC_LBRC, KC_RBRC, KC_BSPC,
        LT(WIN_CAPS,KC_CAPS), LCTL_T(KC_A), LALT_T(KC_S), LWIN_T(KC_D), LSFT_T(KC_F), KC_G,   KC_H,   RSFT_T(KC_J), RWIN_T(KC_K), RALT_T(KC_L), RCTL_T(KC_SCLN), KC_QUOT,          KC_ENT,
        KC_LSFT,              KC_Z,         KC_X,         KC_C,         KC_V,         KC_B,   KC_N,   KC_M,         KC_COMM,      KC_DOT,       KC_SLSH,                  KC_RSFT, TD(TD_FN),
        KC_LCTL,              KC_LWIN,      KC_LALT,                                                  KC_SPC,                                                    KC_RALT, KC_RWIN, KC_RCTL
    ),

    [MAC_CAPS] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // macOS caps layer
        XXXXXXX,  KC_F1,   KC_F2,   KC_F3,       KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,     KC_F9,     KC_F10,    KC_F11,    KC_F12,  _______, _______,
        XXXXXXX,  KC_NUBS, KC_LCTL, TD(TD_SELW), KC_ENT,  XXXXXXX, KC_PGUP, KC_HOME, KC_UP,     KC_END,    KC_PSCR,   XXXXXXX,   XXXXXXX, _______,
        XXXXXXX,  KC_LOPT, KC_LCMD, KC_BSPC,     KC_DEL,  XXXXXXX, KC_PGDN, KC_LEFT, KC_DOWN,   KC_RIGHT,  KC_UNDS,   KC_PLUS,            _______,
        _______,  QK_LEAD, KC_MUTE, KC_VOLD,     KC_VOLU, XXXXXXX, XXXXXXX, XXXXXXX, LSG(KC_3), LSG(KC_4), LSG(KC_5),            _______, XXXXXXX,
        _______,  _______, _______,                                         _______,                                  _______,   _______, _______
    ),

    [WIN_CAPS] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // Windows/Linux caps layer
        XXXXXXX,  KC_F1,   KC_F2,   KC_F3,       KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,     KC_F10,    KC_F11,    KC_F12,  _______, _______,
        XXXXXXX,  KC_NUBS, KC_LWIN, TD(TD_SELW), KC_ENT,  XXXXXXX, KC_PGUP, KC_HOME, KC_UP,   KC_END,    KC_PSCR,   XXXXXXX,   XXXXXXX, _______,
        XXXXXXX,  KC_LCTL, KC_LALT, KC_BSPC,     KC_DEL,  XXXXXXX, KC_PGDN, KC_LEFT, KC_DOWN, KC_RIGHT,  KC_UNDS,   KC_PLUS,            _______,
        _______,  QK_LEAD, KC_MUTE, KC_VOLD,     KC_VOLU, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,   XXXXXXX,              _______, XXXXXXX,
        _______,  _______, _______,                                         _______,                                _______,   _______, _______
    ),

    [FUNC] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // universal navigation layer (HHKB style w/ slight modifications)
        // Fn+A/S/D are the macOS screenshots (Cmd+Shift+3/4/5)
        TD(TD_BOOT), KC_F1,     KC_F2,     KC_F3,     KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,    KC_F10,    KC_F11,        KC_F12,      KC_INS,        KC_DEL,
        QK_LEAD,     XXXXXXX,   XXXXXXX,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PSCR, KC_SCRL,  KC_PAUS,   KC_UP,         XXXXXXX,     _______,
        XXXXXXX,     LSG(KC_3), LSG(KC_4), LSG(KC_5), XXXXXXX, XXXXXXX, KC_ASTR, KC_SLSH, KC_HOME, KC_PGUP,  KC_LEFT,   KC_RIGHT,                   _______,
        _______,     XXXXXXX,   KC_MUTE,   KC_VOLD,   KC_VOLU, XXXXXXX, KC_PLUS, KC_MINS, KC_END,  KC_PGDN,  KC_DOWN,                  _______,     XXXXXXX,
        _______,     _______, _______,                                     _______,                               LCTL(KC_LEFT), LCTL(KC_UP), LCTL(KC_RIGHT)
    ),
};

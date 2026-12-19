/*
 * OSGPlanck Engram keymap
 *
 * An Engram 2.0 layout for my (ohshitgorillas) Planck: 4x12 with a 2U
 * spacebar right of center. The QWERTY keymap is ../ohshitgorillas.
 *
 * Written with macOS mods. On any other host Ctrl and GUI swap, so Cmd is
 * Ctrl and Ctrl is Win (config.h: OSG_OS_SWAP_CTL_GUI).
 */


#include QMK_KEYBOARD_H

#include "ohshitgorillas.h"


enum layers {
    BASE,
    LOWER,     // numbers and symbols
    RAISE,     // navigation
    FN,        // function keys
    FN_RAISE,  // Fn and Raise held together
};

enum keycodes {
    WORD_BS = SAFE_RANGE,  // delete the word before the cursor
    WORD_DEL,              // delete the word after the cursor
};


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_ortho_4x12_2u_right(
        /* Engram 2.0, home row mods on C I E A and H T S N
        The six keys in the middle have Engram's Shift pairs, not the US
        ones: '( ") ,; .: -_ ?! (see engram_shifted)
        */
        KC_ESC,  KC_B,         KC_Y,         KC_O,         KC_U,         KC_QUOT, KC_DQUO, KC_L,         KC_D,         KC_W,         KC_V,         KC_Z,
        KC_LCMD, LCTL_T(KC_C), LOPT_T(KC_I), LCMD_T(KC_E), LSFT_T(KC_A), KC_COMM, KC_DOT,  RSFT_T(KC_H), RCMD_T(KC_T), ROPT_T(KC_S), RCTL_T(KC_N), KC_Q,
        KC_LSFT, KC_G,         KC_X,         KC_J,         KC_K,         KC_MINS, KC_QUES, KC_R,         KC_M,         KC_F,         KC_P,         KC_RSFT,
        KC_LCTL, KC_LOPT,      KC_TAB,       MO(LOWER),    KC_BSPC,      KC_ENT,  KC_SPC,                MO(RAISE),    MO(FN),       KC_NUBS,      QK_LEAD
    ),

    [LOWER] = LAYOUT_ortho_4x12_2u_right(
        // numbers and symbols; . - and ? come through from the base layer
        _______, KC_BSLS, KC_SLSH, KC_LCBR, KC_RCBR, KC_TILD, KC_GRV,  KC_7,    KC_8,    KC_9,    KC_EQL,  KC_AT,
        _______, KC_HASH, KC_DLR,  KC_LBRC, KC_RBRC, KC_CIRC, _______, KC_4,    KC_5,    KC_6,    KC_PLUS, KC_PIPE,
        _______, KC_AMPR, KC_PERC, KC_LT,   KC_GT,   _______, _______, KC_1,    KC_2,    KC_3,    KC_ASTR, _______,
        _______, _______, _______, _______, _______, _______, _______,          KC_0,    _______, _______, _______
    ),

    [RAISE] = LAYOUT_ortho_4x12_2u_right(
        /* navigation, plain mods on the left home row, volume, and the macOS
        screenshot shortcuts on Y O U (nothing on any other host)
        */
        _______, XXXXXXX, LSG(KC_3), LSG(KC_4), LSG(KC_5), XXXXXXX, XXXXXXX, KC_HOME, KC_UP,   KC_END,  KC_PGUP, XXXXXXX,
        _______, KC_LCTL, KC_LOPT,   KC_LCMD,   KC_LSFT,   XXXXXXX, XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, XXXXXXX,
        _______, KC_MUTE, KC_VOLD,   KC_VOLU,   XXXXXXX,   XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
        _______, _______, KC_CAPS,   _______,   KC_DEL,    _______, _______,          _______, _______, _______, _______
    ),

    [FN] = LAYOUT_ortho_4x12_2u_right(
        // function keys, Print Screen, Scroll Lock and Pause, plain mods
        _______, XXXXXXX, KC_PSCR, KC_SCRL, KC_PAUS, XXXXXXX, XXXXXXX, KC_F1,   KC_F2,   KC_F3,   KC_F4,   XXXXXXX,
        _______, KC_LCTL, KC_LOPT, KC_LCMD, KC_LSFT, XXXXXXX, XXXXXXX, KC_F5,   KC_F6,   KC_F7,   KC_F8,   XXXXXXX,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______,
        _______, _______, _______, _______, WORD_BS, _______, _______,          _______, _______, _______, _______
    ),

    [FN_RAISE] = LAYOUT_ortho_4x12_2u_right(
        // Fn and Raise together, in either order: only Backspace changes
        _______, _______, _______, _______, _______,  _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,  _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,  _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, WORD_DEL, _______, _______,          _______, _______, _______, _______
    ),
};


layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, RAISE, FN, FN_RAISE);
}


static bool host_is_apple(void) {
    os_variant_t os = detected_host_os();
    return os == OS_MACOS || os == OS_IOS;
}

// What an Engram key types with Shift held, where that is not what the host
// would type by itself; KC_NO for every other key
static uint16_t engram_shifted(uint16_t keycode) {
    switch (keycode) {
        case KC_QUOT: return KC_LPRN;  // ' (
        case KC_DQUO: return KC_RPRN;  // " )
        case KC_COMM: return KC_SCLN;  // , ;
        case KC_DOT:  return KC_COLN;  // . :
        case KC_QUES: return KC_EXLM;  // ? !
    }
    return KC_NO;
}

bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    static uint16_t shifted_held = KC_NO;  // the Shift pair key now down
    static uint16_t word_held    = KC_NO;  // the word delete shortcut now down

    // Any other key event ends a held Shift pair key, as its own release does
    if (shifted_held != KC_NO) {
        unregister_code16(shifted_held);
        shifted_held = KC_NO;
    }

    switch (keycode) {
        // Opt+Backspace and Opt+Delete on macOS, Ctrl+ on any other host
        case WORD_BS:
        case WORD_DEL:
            if (word_held != KC_NO) {
                unregister_code16(word_held);
                word_held = KC_NO;
            }
            if (record->event.pressed) {
                uint16_t key = keycode == WORD_BS ? KC_BSPC : KC_DEL;
                word_held    = host_is_apple() ? LOPT(key) : LCTL(key);
                register_code16(word_held);
            }
            return false;

        // The screenshot shortcuts mean nothing off macOS
        case LSG(KC_3):
        case LSG(KC_4):
        case LSG(KC_5):
            return host_is_apple();
    }

    // Engram's Shift pairs. Only with Shift alone: with Ctrl, Opt or Cmd held
    // the key is a shortcut and goes out as it is. Not inside a Leader
    // sequence either, which wants the key itself.
    if (!record->event.pressed || !(get_mods() & MOD_MASK_SHIFT) || (get_mods() & ~MOD_MASK_SHIFT)) {
        return true;
    }
#ifdef LEADER_ENABLE
    if (leader_sequence_active()) {
        return true;
    }
#endif
    uint16_t shifted = engram_shifted(keycode);
    if (shifted == KC_NO) {
        return true;
    }

    // This key is typed here, so the features that run after this function
    // never see it. Tell them: every one of these symbols ends a word.
#ifdef CAPS_WORD_ENABLE
    caps_word_off();
#endif
#ifdef AUTOCORRECT_ENABLE
    if (!process_autocorrect(shifted, record)) {
        return false;
    }
#endif

    if (IS_QK_MODS(shifted)) {
        // a shifted symbol: Shift is already down
        register_code16(shifted);
    } else {
        // an unshifted symbol: lift Shift for this one key
        const uint8_t mods = get_mods();
        unregister_mods(MOD_MASK_SHIFT);
        register_code16(shifted);
        set_mods(mods);
    }
    shifted_held = shifted;
    return false;
}


// set badkeys function: the dedicated mods beep, to train the home row mods
void set_badkeys(void) {
    enable_badkeys();
    add_badkey_by_position(3, 0);  // ctrl
    add_badkey_by_position(3, 1);  // opt
    add_badkey_by_position(1, 0);  // cmd
}


// post init user function
void keyboard_post_init_user(void) {
    set_badkeys();
}

/*
 * Traditional ANSI keymap for the KeebsForAll Freebird TKL on a Cipulot EC TKL X PCB
 *
 * Stock ANSI TKL with F13, 6.25U spacebar, Fn second from the right.
 * F13 is Compose, and so is a double tap of Fn (as on the HHKB).
 * On macOS/iOS, Print Screen, Scroll Lock and Pause take the screenshots
 * (Cmd+Shift+3, 4 and 5); any other host gets the keys themselves, and so
 * does a Mac with Fn held.
 *
 * The tkl_f13_ansi community layout. LAYOUT_tkl_f13_ansi on ec_tkl_x lives in
 * the owner's QMK fork, wired from Cipulot's VIA definition (F13, unified
 * backspace, left shift and right shift, ANSI, bottom row 6.25U).
*/

#include QMK_KEYBOARD_H


// OS awareness and the Leader sequences live in users/ohshitgorillas
// (rules.mk: USER_NAME, config.h: OSG_OS_SWAP_ALT_GUI)
// macOS/iOS:        Ctrl | Opt | Cmd | Space | Cmd | Opt | Fn | Ctrl
// any other host:   Ctrl | Win | Alt | Space | Alt | Win | Fn | Ctrl

// Print Screen, Scroll Lock and Pause stay KC_PSCR, KC_SCRL and KC_PAUS in the
// keymap; the userspace turns them into the macOS screenshots on a macOS/iOS
// host (config.h: OSG_MAC_SCREENSHOT_KEYS), unless Fn is held

// Caps Word: double tap Left Shift (config.h)


// tap dances
// TD_BOOT stays 0: a keymap VIA has stored holds Fn+Esc as TD(0)
enum { TD_BOOT, TD_FN };

// Fn: hold for the Fn layer, double tap for Compose
#define FN_KEY TD(TD_FN)


// keymap
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_tkl_f13_ansi(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3, KC_F4, KC_F5, KC_F6,  KC_F7, KC_F8, KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_NUBS,    KC_PSCR, KC_SCRL, KC_PAUS,
        KC_GRV,  KC_1,    KC_2,    KC_3,  KC_4,  KC_5,  KC_6,   KC_7,  KC_8,  KC_9,    KC_0,    KC_MINS, KC_EQL,  KC_BSPC,    KC_INS,  KC_HOME, KC_PGUP,
        KC_TAB,  KC_Q,    KC_W,    KC_E,  KC_R,  KC_T,  KC_Y,   KC_U,  KC_I,  KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS,    KC_DEL,  KC_END,  KC_PGDN,
        KC_CAPS, KC_A,    KC_S,    KC_D,  KC_F,  KC_G,  KC_H,   KC_J,  KC_K,  KC_L,    KC_SCLN, KC_QUOT,          KC_ENT,
        KC_LSFT,          KC_Z,    KC_X,  KC_C,  KC_V,  KC_B,   KC_N,  KC_M,  KC_COMM, KC_DOT,  KC_SLSH,          KC_RSFT,             KC_UP,
        KC_LCTL, KC_LALT, KC_LGUI,                      KC_SPC,                        KC_RGUI, KC_RALT, FN_KEY,  KC_RCTL,    KC_LEFT, KC_DOWN, KC_RGHT
    ),

    [1] = LAYOUT_tkl_f13_ansi(
        // Fn+Esc x3 bootloader, Fn+Q leader, Fn+W/E select word/line,
        // Fn+F one-shot Hyper, media on Fn+arrows: Left/Right volume down/up, Up eject, Down mute
        TD(TD_BOOT), _______,   _______,   _______,   _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,    _______, _______, _______,
        _______,     _______,   _______,   _______,   _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,    _______, _______, _______,
        _______,     QK_LEAD,   SELWORD,   SELLINE,   _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,    _______, _______, _______,
        _______,     _______,   _______,   _______,   OS_HYPR, _______, _______, _______, _______, _______, _______, _______,          _______,
        _______,                _______,   _______,   _______, _______, _______, _______, _______, _______, _______, _______,          _______,             KC_EJCT,
        _______,     _______,   _______,                                _______,                            _______, _______, _______, _______,    KC_VOLD, KC_MUTE, KC_VOLU
    ),
};


// Fn tap dance: hold for the Fn layer, double tap for Compose
// The dance ends when another key is pressed or the tapping term runs out.
// Held at that point, Fn turns the Fn layer on until it is released.
void fn_finished(tap_dance_state_t *state, void *user_data) {
    if (state->pressed) {
        layer_on(1);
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
    layer_off(1);
}

// Fn+Esc tap dance: exactly three taps for the bootloader, anything else does nothing
void boot_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 3) {
        reset_keyboard();
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_BOOT] = ACTION_TAP_DANCE_FN(boot_finished),
    [TD_FN]   = ACTION_TAP_DANCE_FN_ADVANCED_WITH_RELEASE(NULL, fn_released, fn_finished, fn_reset),
};

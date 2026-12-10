/*
 * Traditional ANSI keymap for the KeebsForAll Freebird TKL on a Cipulot EC TKL X PCB
 *
 * Stock ANSI TKL with F13, 6.25U spacebar, Fn second from the right.
 * F13 is compose (the same key the HHKB sends on Fn+Q).
 *
 * Upstream ec_tkl_x names no layout with a 6.25U bottom row, so this uses
 * LAYOUT_all. XXXXXXX marks the matrix positions this layout leaves empty.
 * Wiring from Cipulot's VIA definition (F13, unified backspace, left shift
 * and right shift, ANSI, bottom row 6.25U).
*/

#include QMK_KEYBOARD_H


// OS awareness and the Leader sequences live in users/ohshitgorillas
// (rules.mk: USER_NAME, config.h: OSG_OS_SWAP_ALT_GUI)
// macOS/iOS:        Ctrl | Opt | Cmd | Space | Cmd | Opt | Fn | Ctrl
// any other host:   Ctrl | Win | Alt | Space | Alt | Win | Fn | Ctrl


// keymap
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_all(
        KC_ESC,  KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,  KC_F12,  KC_NUBS,             KC_PSCR, KC_SCRL, KC_PAUS,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,    KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_MINS, KC_EQL,  XXXXXXX, KC_BSPC,    KC_INS,  KC_HOME, KC_PGUP,
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_LBRC, KC_RBRC, KC_BSLS, XXXXXXX,    KC_DEL,  KC_END,  KC_PGDN,
        KC_CAPS, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT, XXXXXXX, KC_ENT,
        KC_LSFT, XXXXXXX, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,    KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, XXXXXXX, KC_RSFT, XXXXXXX,             KC_UP,
        KC_LCTL, KC_LALT, KC_LGUI,          XXXXXXX,          KC_SPC,           XXXXXXX,          KC_RGUI, KC_RALT, MO(1),   KC_RCTL,    KC_LEFT, KC_DOWN, KC_RGHT
    ),

    [1] = LAYOUT_all(
        // Fn+Esc bootloader, Fn+` leader, HHKB-style media on Fn+A/S/D/F
        QK_BOOT, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,             _______, _______, _______,
        QK_LEAD, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, XXXXXXX, _______,    _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, XXXXXXX,    _______, _______, _______,
        _______, KC_VOLD, KC_VOLU, KC_MUTE, KC_EJCT, _______, _______, _______, _______, _______, _______, _______, XXXXXXX, _______,
        _______, XXXXXXX, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, XXXXXXX, _______, XXXXXXX,             _______,
        _______, _______, _______,          XXXXXXX,          _______,          XXXXXXX,          _______, _______, _______, _______,    _______, _______, _______
    ),
};

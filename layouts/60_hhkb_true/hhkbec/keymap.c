/*
Keymap for the HHKB Professional

This keyboard has been upgraded with a Cipulot EC60X SE PCB.
It keeps the true HHKB bottom row, aka 1U 1.5U 6U 1.5U 1U.
*/

#include QMK_KEYBOARD_H


// OS awareness and the Leader sequences live in users/ohshitgorillas
// (rules.mk: USER_NAME, config.h: OSG_OS_SWAP_ALT_GUI)
// macOS/iOS keeps the stock HHKB mods:  Opt | Cmd | Space | Cmd | Opt
// any other host swaps Alt and GUI:     Win | Alt | Space | Alt | Win


// tap dances
enum { TD_FN, TD_BOOT };


// keymap
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_60_hhkb_true(
        // Traditional HHKB layout
        KC_ESC,    KC_1,      KC_2,      KC_3,      KC_4,      KC_5,      KC_6,      KC_7,      KC_8,      KC_9,      KC_0,      KC_MINS,   KC_EQL,    KC_BSLS,   KC_GRAVE,
        KC_TAB,    KC_Q,      KC_W,      KC_E,      KC_R,      KC_T,      KC_Y,      KC_U,      KC_I,      KC_O,      KC_P,      KC_LBRC,   KC_RBRC,   KC_BSPC,
        KC_LCTL,   KC_A,      KC_S,      KC_D,      KC_F,      KC_G,      KC_H,      KC_J,      KC_K,      KC_L,      KC_SCLN,   KC_QUOT,              KC_ENT,
        KC_LSFT,              KC_Z,      KC_X,      KC_C,      KC_V,      KC_B,      KC_N,      KC_M,      KC_COMM,   KC_DOT,    KC_SLSH,   KC_RSFT,   TD(TD_FN),
                   KC_LALT,   KC_LGUI,                                               KC_SPC,                                                KC_RGUI,   KC_RALT
    ),

    [1] = LAYOUT_60_hhkb_true(
        // Stock HHKB function layer, plus Leader, select word/line, screenshots and Hyper
        // macOS version
        TD(TD_BOOT), KC_F1,       KC_F2,       KC_F3,       KC_F4,       KC_F5,       KC_F6,       KC_F7,       KC_F8,       KC_F9,       KC_F10,      KC_F11,      KC_F12,      KC_INS,      KC_DEL,
        KC_CAPS,     QK_LEAD,     SELWORD,     SELLINE,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     KC_PSCR,     KC_SCRL,     KC_PAUS,     KC_UP,       XXXXXXX,     _______,
        _______,     KC_VOLD,     KC_VOLU,     KC_MUTE,     KC_EJCT,     XXXXXXX,     KC_PAST,     KC_PSLS,     KC_HOME,     KC_PGUP,     KC_LEFT,     KC_RIGHT,                 KC_PENT,
        _______,                  LSG(KC_3),   LSG(KC_4),   LSG(KC_5),   OS_HYPR,     XXXXXXX,     KC_PPLS,     KC_PMNS,     KC_END,      KC_PGDN,     KC_DOWN,     _______,     XXXXXXX,
                     _______,     _______,                                                         _______,                                                         KC_STOP,     _______
    ),

    [2] = LAYOUT_60_hhkb_true(
        // Stock HHKB function layer, plus Leader and select word/line
        // Windows version
        TD(TD_BOOT), KC_F1,       KC_F2,       KC_F3,       KC_F4,       KC_F5,       KC_F6,       KC_F7,       KC_F8,       KC_F9,       KC_F10,      KC_F11,      KC_F12,      KC_INS,      KC_DEL,
        KC_CAPS,     QK_LEAD,     SELWORD,     SELLINE,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     KC_PSCR,     KC_SCRL,     KC_PAUS,     KC_UP,       XXXXXXX,     _______,
        _______,     KC_VOLD,     KC_VOLU,     KC_MUTE,     KC_EJCT,     XXXXXXX,     KC_PAST,     KC_PSLS,     KC_HOME,     KC_PGUP,     KC_LEFT,     KC_RIGHT,                 KC_PENT,
        _______,                  XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     XXXXXXX,     KC_PPLS,     KC_PMNS,     KC_END,      KC_PGDN,     KC_DOWN,     _______,     XXXXXXX,
                     _______,     _______,                                                         _______,                                                         KC_STOP,     _______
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
    [TD_FN] = ACTION_TAP_DANCE_FN_ADVANCED_WITH_RELEASE(NULL, fn_released, fn_finished, fn_reset),
    [TD_BOOT] = ACTION_TAP_DANCE_FN(boot_finished),
};


// Lighting: no underglow. The strip stays dark, and caps lock turns it white
// at full brightness so it shows through the case's indicator window.
static const rgblight_segment_t PROGMEM caps_indicator[] = RGBLIGHT_LAYER_SEGMENTS({0, RGBLIGHT_LED_COUNT, HSV_WHITE});

static const rgblight_segment_t *const PROGMEM caps_indicator_layers[] = RGBLIGHT_LAYERS_LIST(caps_indicator);

void keyboard_post_init_user(void) {
    rgblight_layers = caps_indicator_layers;
    rgblight_disable_noeeprom();
}

bool led_update_user(led_t led_state) {
    rgblight_set_layer_state(0, led_state.caps_lock);
    return true;
}

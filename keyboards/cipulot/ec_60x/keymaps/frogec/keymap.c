/*
 * FrogEC: the Frog Mini EC (Cipulot EC60X SE, 7u HHKB bottom row)
 *
 * A traditional HHKB base layer and Fn layer, as in tradhhkb, with these
 * changes:
 *
 *   Fn, Fn                 Compose (two taps, nothing in between)
 *   Fn+W, Fn+E             select word, select line
 *   Fn+Esc                 Esc; tapped three times, bootloader
 *   Fn+X, Fn+C, Fn+V       Mute, Vol Down, Vol Up (stock: Fn+D, Fn+A, Fn+S)
 *   Fn+RShift+A, S, D      macOS: Cmd+Shift+3, 4, 5 (screenshot tools)
 *   Fn+G, then a letter    macOS: go to an app (see goto_chord below)
 *
 * The wiring, OS detection, leader sequences and caps lock indicator come
 * from ../tradhhkb/keymap.c, which is built here without its own layers
 * (TRADHHKB_NO_LAYERS in config.h).
 */

#include "../tradhhkb/keymap.c"

enum { TD_FN, TD_BOOT };

enum {
    SHOT_3 = SAFE_RANGE, // Cmd+Shift+3 with right Shift held, on macOS
    SHOT_4,
    SHOT_5,
    GOTO_APP, // the next letter picks an app, on macOS
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // Traditional HHKB layout
        KC_ESC,  KC_1,    KC_2,    KC_3, KC_4, KC_5, KC_6, KC_7,   KC_8,    KC_9,   KC_0,    KC_MINS, KC_EQL,  KC_BSLS, KC_GRAVE,
        KC_TAB,  KC_Q,    KC_W,    KC_E, KC_R, KC_T, KC_Y, KC_U,   KC_I,    KC_O,   KC_P,    KC_LBRC, KC_RBRC, KC_BSPC,
        KC_LCTL, KC_A,    KC_S,    KC_D, KC_F, KC_G, KC_H, KC_J,   KC_K,    KC_L,   KC_SCLN, KC_QUOT,          KC_ENT,
        KC_LSFT, KC_Z,    KC_X,    KC_C, KC_V, KC_B, KC_N, KC_M,   KC_COMM, KC_DOT, KC_SLSH,          KC_RSFT, TD(TD_FN),
        XXXXXXX, KC_LALT, KC_LWIN,                         KC_SPC,                           KC_RWIN, KC_RALT, XXXXXXX
    ),

    [1] = LAYOUT_60_ansi_tsangan_split_bs_rshift(
        // Traditional HHKB function layer with the changes listed above,
        // plus Compose at Fn+Q and Leader at Fn+Z as in tradhhkb
        TD(TD_BOOT), KC_F1, KC_F2, KC_F3,   KC_F4,   KC_F5,   KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,   KC_F12,  KC_INS,  KC_DEL,
        KC_CAPS, KC_NUBS, SELECT_WORD, SELECT_LINE, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_PSCR, KC_SCRL, KC_PAUS, KC_UP, XXXXXXX, _______,
        _______, SHOT_3,  SHOT_4,  SHOT_5,  KC_EJCT, GOTO_APP, KC_PAST, KC_PSLS, KC_HOME, KC_PGUP, KC_LEFT, KC_RIGHT,         KC_PENT,
        _______, QK_LEAD, KC_MUTE, KC_VOLD, KC_VOLU, XXXXXXX, KC_PPLS, KC_PMNS, KC_END,  KC_PGDN, KC_DOWN,           _______, XXXXXXX,
        XXXXXXX, _______, _______,                                     _______,                            KC_STOP,  _______, XXXXXXX
    ),
};
// clang-format on


/*
 * Tap dances
 *
 * Fn turns the Fn layer on at each press and off at each release, so it acts
 * as a plain momentary layer key. QMK ends a dance when another key is
 * pressed or the tap window runs out, so a second release that finds the
 * dance still open is a clean double tap, and that sends Compose.
 *
 * Fn+Esc sends Esc on the first two taps, and the third tap inside the window
 * starts the bootloader.
 */

static void fn_each_tap(tap_dance_state_t *state, void *user_data) {
    layer_on(1);
}

static void fn_each_release(tap_dance_state_t *state, void *user_data) {
    layer_off(1);
    if (state->count == 2 && !state->finished) {
        tap_code(KC_NUBS);
        state->finished = true; // close the dance now, not at the timeout
    }
}

static void fn_reset(tap_dance_state_t *state, void *user_data) {
    layer_off(1);
}

static void boot_each_tap(tap_dance_state_t *state, void *user_data) {
    if (state->count >= 3) {
        reset_keyboard();
    } else {
        register_code(KC_ESC);
    }
}

static void boot_each_release(tap_dance_state_t *state, void *user_data) {
    unregister_code(KC_ESC);
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_FN]   = ACTION_TAP_DANCE_FN_ADVANCED_WITH_RELEASE(fn_each_tap, fn_each_release, NULL, fn_reset),
    [TD_BOOT] = ACTION_TAP_DANCE_FN_ADVANCED_WITH_RELEASE(boot_each_tap, boot_each_release, NULL, NULL),
};

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case TD(TD_FN):
        case TD(TD_BOOT):
            return FROGEC_TAP_WINDOW;
        default:
            return TAPPING_TERM;
    }
}


/*
 * macOS extras
 *
 * Go to app: Fn+G, then a letter. Each app has a chord that nothing else
 * types, and Karabiner-Elements on the Mac opens the app for it. The rules
 * are in karabiner_goto_app.json beside this file, and the two lists must
 * match. The letter is read from the base layer by key position, so it works
 * with Fn still held or already released.
 */

static bool host_is_apple(void) {
    os_variant_t os = detected_host_os();
    return os == OS_MACOS || os == OS_IOS;
}

static uint16_t goto_chord(uint16_t letter) {
    switch (letter) {
        case KC_S: return G(KC_F23);   // Signal
        case KC_D: return LCA(KC_F23); // Discord
        case KC_W: return A(KC_F23);   // WhatsApp
        case KC_A: return LCS(KC_F23); // Safari
        case KC_E: return G(KC_F24);   // Outlook
        case KC_T: return A(KC_F24);   // iTerm2
        case KC_R: return LCA(KC_F24); // Roon
        case KC_M: return LCS(KC_F24); // iMessage
        case KC_V: return LCG(KC_F24); // VS Code
        case KC_C: return LSA(KC_F24); // Calculator
        case KC_L: return LAG(KC_F24); // Claude
        case KC_B: return KC_F14;      // Firefox
        default:   return KC_NO;
    }
}

static bool     goto_armed = false;
static uint16_t goto_timer;
static bool     goto_letter_down = false; // the letter that picked the app is still held
static keypos_t goto_letter_key;

// The letter after Fn+G is taken here, before any module or the Fn layer's own
// keycode for that key (select word on W and E, say) gets to act on it.
bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed) {
        // drop the release of the letter whose press was taken below
        if (goto_letter_down && record->event.key.row == goto_letter_key.row && record->event.key.col == goto_letter_key.col) {
            goto_letter_down = false;
            return false;
        }
    } else if (goto_armed && keycode != GOTO_APP) {
        if (timer_elapsed(goto_timer) > FROGEC_GOTO_TIMEOUT) {
            goto_armed = false;
        } else {
            // Only a letter ends the prefix. Fn, Shift and the rest pass through.
            uint16_t letter = keymap_key_to_keycode(0, record->event.key);
            if (letter >= KC_A && letter <= KC_Z) {
                goto_armed = false;
                uint16_t chord = goto_chord(letter);
                if (chord != KC_NO) {
                    tap_code16(chord);
                }
                goto_letter_down = true;
                goto_letter_key  = record->event.key;
                return false;
            }
        }
    }
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case SHOT_3 ... SHOT_5:
            if (record->event.pressed && host_is_apple() && get_mods() == MOD_BIT(KC_RSFT)) {
                tap_code16(G(KC_3 + (keycode - SHOT_3))); // right Shift is already down
            }
            return false;
        case GOTO_APP:
            if (record->event.pressed && host_is_apple()) {
                goto_armed = true;
                goto_timer = timer_read();
            }
            return false;
    }
    return true;
}

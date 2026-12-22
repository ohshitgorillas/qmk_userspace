/*
 * oh shit, gorillas!'s Engram 2.0-Planck adaptation
 *
 * Adapts the Engram 2.0 layout to a 4x12 ortholinear keyboard.
 *
 * Features:
 * - A 2U spacebar offset 1U to the right of center.
 * - Backspace and Enter as left-handed thumb buttons.
 * - For non-Apple operating systems, Cmd → Ctrl and Ctrl → Win
 * - Uses RBG underglow as a Caps Lock indicator.
 */


#include QMK_KEYBOARD_H

#include "ohshitgorillas.h"
#include "callum_mods.h"
#include "switcher.h"
#include "gorilla_layers.h"


enum layers {
    BASE,
    LOWER,         // numbers and symbols
    RAISE,         // navigation
    EXTEND,        // function keys
    EXTEND_RAISE,  // Extend and Raise held together
};

enum tap_dances {
    TD_CAPS,  // 1 tap: Caps Word, 2 taps: Caps Lock
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_ortho_4x12_2u_right(
        /* Engram 2.0. No home row mods: the mods are the keys on the edges.
        The six keys in the middle have Engram's Shift pairs, not the US
        ones: '( ") ,; .: -_ ?! (see custom_shift_keys)
        */
        KC_ESC,  KC_B,    KC_Y,   KC_O,      KC_U,    KC_QUOT, KC_DQUO, KC_L, KC_D,      KC_W,       KC_V,    KC_Z,
        KC_LCMD, KC_C,    KC_I,   KC_E,      KC_A,    KC_COMM, KC_DOT,  KC_H, KC_T,      KC_S,       KC_N,    KC_Q,
        KC_LSFT, KC_G,    KC_X,   KC_J,      KC_K,    KC_MINS, KC_QUES, KC_R, KC_M,      KC_F,       KC_P,    KC_RSFT,
        KC_LCTL, KC_LOPT, KC_TAB, MO(LOWER), KC_BSPC, KC_ENT,  KC_SPC,            MO(RAISE), MO(EXTEND), KC_NUBS, TD(TD_CAPS)
    ),

    [LOWER] = LAYOUT_ortho_4x12_2u_right(
        // numbers and symbols; , . and - come through from the base layer, and
        // Compose is Leader
        _______, KC_AMPR, KC_DLR,  KC_LCBR, KC_RCBR, KC_CIRC, KC_GRV,  KC_7, KC_8, KC_9,    KC_BSLS, KC_PIPE,
        _______, KC_EQL,  KC_ASTR, KC_LBRC, KC_RBRC, _______, _______, KC_4, KC_5, KC_6,    KC_SLSH, KC_TILD,
        _______, KC_AT,   KC_HASH, KC_LT,   KC_GT,   _______, KC_PLUS, KC_1, KC_2, KC_3,    KC_PERC, _______,
        _______, _______, _______, _______, _______, _______, _______,           KC_0, _______, QK_LEAD, _______
    ),

    [RAISE] = LAYOUT_ortho_4x12_2u_right(
        /* navigation, one-shot Cmd Ctrl Shift Opt on the home row from the
        Cmd key to E (the callum_mods module, keymap.json), Cut Copy Paste on Y O U, select
        line and select word on J and K (the select_word module, keymap.json),
        Backspace deletes a word, and outdent, comment out and indent on R M F:
        Cmd+[ Cmd+/ Cmd+], which the Ctrl/GUI swap turns into Ctrl+[ / ] on a
        host that is not macOS. A is the app switcher (the switcher module,
        keymap.json): each tap moves to the next app, the arrows move too, and
        letting go of Raise opens the one highlighted
        */
        _______, KC_UNDO, KC_CUT,  KC_COPY, KC_PSTE, XXXXXXX, XXXXXXX, KC_HOME, KC_UP,   KC_END,  KC_PGUP, XXXXXXX,
        CM_CMD,  CM_CTL,  CM_SFT,  CM_OPT,  SWTCH,   XXXXXXX, XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, XXXXXXX,
        _______, XXXXXXX, XXXXXXX, SELLINE, SELWORD, XXXXXXX, XXXXXXX, LCMD(KC_LBRC), LCMD(KC_SLSH), LCMD(KC_RBRC), XXXXXXX, _______,
        _______, _______, _______, _______, LOPT(KC_BSPC), _______, _______,        _______, _______, _______, _______
    ),

    [EXTEND] = LAYOUT_ortho_4x12_2u_right(
        /* function keys, the one-shot mods as on Raise and a one-shot Hyper on
        A, volume, Backspace is Delete, and Print Screen, Scroll Lock and Pause on Y O U, which
        on macOS are the screenshot shortcuts (see process_record_keymap).
        B locks Lower or Raise, whichever key is tapped next, and unlocks it
        (the gorilla_layers module, keymap.json; see is_gorilla_lockable)
        */
        _______, GL_LOCK, KC_PSCR, KC_SCRL, KC_PAUS,       XXXXXXX, XXXXXXX, KC_F1, KC_F2,   KC_F3,   KC_F4,   XXXXXXX,
        CM_CMD,  CM_CTL,  CM_SFT,  CM_OPT,  CM_HYPR,       XXXXXXX, XXXXXXX, KC_F5, KC_F6,   KC_F7,   KC_F8,   XXXXXXX,
        _______, XXXXXXX, KC_MUTE, KC_VOLD, KC_VOLU,       XXXXXXX, XXXXXXX, KC_F9, KC_F10,  KC_F11,  KC_F12,  _______,
        _______, _______, _______, _______, KC_DEL,        _______, _______,            _______, _______, _______, _______
    ),

    [EXTEND_RAISE] = LAYOUT_ortho_4x12_2u_right(
        // Extend and Raise together, in either order: Backspace changes, and
        // Y O U are the real Print Screen, Scroll Lock and Pause on macOS
        _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______,      _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, LOPT(KC_DEL), _______, _______,              _______, _______, _______, _______
    ),
};


// This is what makes Raise + Extend turn on EXTEND_RAISE: QMK calls this
// function every time a layer goes on or off, and update_tri_layer_state
// switches the third layer on while the first two are both on.
layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, RAISE, EXTEND, EXTEND_RAISE);
}


// The bottom-right corner: one tap toggles Caps Word, two taps Caps Lock.
// While Caps Lock is on, one tap turns it off. The dance ends at once when
// another key goes down, so the letter after a single tap is already
// capitalized.
//
// Caps Word ends on the press of any key it does not know, this one included,
// before the dance has finished. So whether it was on is taken here, ahead of
// Caps Word: pre_process_record_user runs before the rest of QMK.
static bool caps_word_was_on = false;

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == TD(TD_CAPS) && record->event.pressed) {
        caps_word_was_on = is_caps_word_on();
    }
    return true;
}

void caps_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count >= 2 || host_keyboard_led_state().caps_lock) {
        caps_word_off();
        tap_code(KC_CAPS);
    } else if (caps_word_was_on) {
        caps_word_off();
    } else {
        caps_word_on();
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_CAPS] = ACTION_TAP_DANCE_FN(caps_finished),
};


// Engram 2.0's Shift pairs: what the six middle keys type with Shift held.
// The custom_shift_keys module (keymap.json) does the work; with Ctrl, Opt or
// Cmd also held the key goes out as it is (CUSTOM_SHIFT_KEYS_NEGMODS, config.h)
const custom_shift_key_t custom_shift_keys[] = {
    {KC_QUOT, KC_LPRN},  // ' (
    {KC_DQUO, KC_RPRN},  // " )
    {KC_COMM, KC_SCLN},  // , ;
    {KC_DOT,  KC_COLN},  // . :
    {KC_QUES, KC_EXLM},  // ? !
};


// While the app switcher is open, the Raise arrows move through it instead of
// opening the highlighted app (SWITCHER_ENABLE_SECONDARY_KEYS, config.h)
SWITCHER_SECONDARY_KEYS(
    {KC_LEFT,  KC_LEFT},
    {KC_RIGHT, KC_RIGHT},
    {KC_UP,    KC_UP},
    {KC_DOWN,  KC_DOWN},
);


// Extend+B locks Lower or Raise, whichever key is tapped next. Extend can't be
// locked: tapping it while the lock waits is passed over. While a layer is
// locked, holding its key shows the base layer: Extend+B, Lower, H, Lower+H
// types 4h. Extend+B again unlocks. With Raise locked, Extend gives
// Extend+Raise, whose B is Extend's.
bool is_gorilla_lockable(uint8_t layer) {
    return layer == LOWER || layer == RAISE;
}


// The one-shot mods swap Ctrl and GUI on a host that is not macOS, as the
// plain modifier keys do (OSG_OS_SWAP_CTL_GUI, config.h)
uint8_t get_callum_mods(uint16_t keycode) {
    uint8_t mods = callum_mods_default(keycode);
    if (keymap_config.swap_lctl_lgui) {
        const uint8_t ctl = mods & MOD_BIT(KC_LCTL) ? MOD_BIT(KC_LGUI) : 0;
        const uint8_t gui = mods & MOD_BIT(KC_LGUI) ? MOD_BIT(KC_LCTL) : 0;
        mods = (mods & ~(MOD_BIT(KC_LCTL) | MOD_BIT(KC_LGUI))) | ctl | gui;
    }
    return mods;
}

// The following function handles OS awareness.
// - Raise+Bksp and Extend+Raise+Bksp use Opt on macOS and Ctrl otherwise
// - QMK's built in undo, cut, copy, and paste keycodes don't work on macOS
//   and need to be converted to Cmd+Z,X,C,V respectively
// - PrtSc, ScrLk, and Pause convert to macOS screenshot functions
// The leader's sequence so far (quantum/leader.c)
extern uint16_t leader_sequence[];
extern uint8_t  leader_sequence_size;

bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // Leader, x, c, Caps: the leader would store the tap dance, which it
        // drops as a layer key, so give it Caps Lock in its place. xcase then
        // toggles Caps Lock for each space. The release is taken too, so the
        // tap dance never sees the key.
        case TD(TD_CAPS): {
            static bool caps_to_leader = false;
            if (record->event.pressed) {
                caps_to_leader = leader_sequence_active() && leader_sequence_size >= 2 &&
                                 leader_sequence[0] == KC_X && leader_sequence[1] == KC_C;
                if (caps_to_leader && !leader_sequence_add(KC_CAPS)) {
                    leader_end();  // sequence full: end it, as the leader does
                }
            }
            return !caps_to_leader;
        }

        // Raise+Backspace and Extend+Raise+Backspace delete a word. The
        // layers write them as Opt+Backspace and Opt+Delete, which is right
        // for macOS. Any other host wants Ctrl in place of Opt. Only those two
        // keys match here: Backspace with the Opt/Alt key held is untouched.
        case LOPT(KC_BSPC):
        case LOPT(KC_DEL):
            if (host_is_apple()) {
                return true;
            }
            if (record->event.pressed) {
                register_code16(LCTL(QK_MODS_GET_BASIC_KEYCODE(keycode)));
            } else {
                unregister_code16(LCTL(QK_MODS_GET_BASIC_KEYCODE(keycode)));
            }
            return false;

        // Undo, Cut, Copy and Paste: hosts ignore the HID keys, so send the
        // shortcuts, Cmd+Z X C V on macOS and Ctrl+Z X C V on any other host.
        // Shift held with Undo adds to it, so Shift+Undo is Redo (Cmd+Shift+Z)
        case KC_UNDO:
        case KC_CUT:
        case KC_COPY:
        case KC_PSTE: {
            uint16_t shortcut = keycode == KC_UNDO ? KC_Z : keycode == KC_CUT ? KC_X : keycode == KC_COPY ? KC_C : KC_V;
            shortcut = host_is_apple() ? LCMD(shortcut) : LCTL(shortcut);
            if (record->event.pressed) {
                register_code16(shortcut);
            } else {
                unregister_code16(shortcut);
            }
            return false;
        }

        // On macOS these are the screenshot shortcuts Cmd+Shift+3, 4 and 5:
        // whole screen, selection, toolbar. Any other host gets the keys, and
        // so does macOS while Extend is held with Raise, for a VM or a remote
        // session. Only the press is taken: a release always goes through, so
        // a real key is still released if a layer key comes up first.
        case KC_PSCR:
        case KC_SCRL:
        case KC_PAUS:
            if (!record->event.pressed || !host_is_apple() || IS_LAYER_ON(EXTEND_RAISE)) {
                return true;
            }
            tap_code16(keycode == KC_PSCR ? LSG(KC_3) : keycode == KC_SCRL ? LSG(KC_4) : LSG(KC_5));
            return false;
    }
    return true;
}


// Lighting off except to indicate Caps Lock
// Caps lock engages RBG to white at full brightness
void keyboard_post_init_user(void) {
#ifdef RGBLIGHT_ENABLE
    if (rgblight_is_enabled()) {
        rgblight_disable();
    }
#endif
}

#ifdef RGBLIGHT_ENABLE
bool led_update_user(led_t led_state) {
    if (led_state.caps_lock) {
        rgblight_enable_noeeprom();
        rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
        rgblight_sethsv_noeeprom(0, 0, 255);  // white, as bright as the board allows
    } else {
        rgblight_disable_noeeprom();
    }
    return true;
}
#endif

/*
 * oh shit, gorillas!'s Engram 2.0-Planck adaptation
 *
 * Adapts the Engram 2.0 layout to a 4x12 ortholinear keyboard.
 *
 * Features:
 * - A 2U spacebar offset 1U to the right of center.
 * - Figs, Backspace and Enter under the left thumb.
 * - For non-Apple operating systems, Cmd → Ctrl and Ctrl → Win
 * - Uses RGB underglow to show Caps Word (blue), Caps Message (cyan) and
 *   Caps Lock (white), and the speaker to mark them and the Leader.
 * - Func+Esc tapped three times is the bootloader.
 */


#include "keycodes.h"
#include "quantum_keycodes.h"
#include QMK_KEYBOARD_H

#include "ohshitgorillas.h"
#include "callum_mods.h"
#include "switcher.h"
#include "gorilla_layers.h"
#include "caps_message.h"


enum layers {
    BASE,
    FIGS,  // numbers and symbols
    EDIT,  // navigation
    FUNC,   // function keys
};

// Edit's code editor keys: Cmd+[, Cmd+] and Cmd+/ on macOS, Ctrl elsewhere
// (OSG_OS_SWAP_CTL_GUI, config.h)
#define OUTDENT LCMD(KC_LBRC)
#define INDENT  LCMD(KC_RBRC)
#define COMMENT LCMD(KC_SLSH)

// The next window of the same app, Cmd+` on macOS; Shift goes back
#define NEXTWIN LCMD(KC_GRV)

// `'`, `"`, `,`, `.`, `-` and `?` held past LAUGH_TERM (config.h) type "lmfao",
// "rofl", "lmao", "lol", "oof" and "wtf" (see process_laugh). The layer is never
// used: only QMK's tap or hold is. LT takes an unshifted key only, so `"` is LT
// on `'` with layer 1 to tell it apart, `?` is LT on `/`, and process_laugh
// types `"` and `?` for their taps.
#define LMFAO_Q LT(0, KC_QUOT)
#define ROFL_DQ LT(1, KC_QUOT)
#define LMAO_CM LT(0, KC_COMM)
#define LOL_DOT LT(0, KC_DOT)
#define OOF_MIN LT(0, KC_MINS)
#define WTF_QM  LT(0, KC_SLSH)

enum custom_keycodes {
    NEXTTAB = SAFE_RANGE,  // the next tab; Shift goes back (see process_next_tab)
};

enum tap_dances {
    TD_CAPS,  // 1 tap: Caps Word, 2 taps: Caps Message, 3 taps: Caps Lock
    TD_BOOT,  // exactly 3 taps: bootloader, anything else does nothing
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [BASE] = LAYOUT_ortho_4x12_2u_right(
        // base layer
        KC_ESC,  KC_B,    KC_Y,    KC_O,    KC_U,    LMFAO_Q, ROFL_DQ, KC_L,    KC_D,    KC_W,    KC_V,    KC_Z,
        KC_LCMD, KC_C,    KC_I,    KC_E,    KC_A,    LMAO_CM, LOL_DOT, KC_H,    KC_T,    KC_S,    KC_N,    KC_Q,
        KC_LSFT, KC_G,    KC_X,    KC_J,    KC_K,    OOF_MIN, WTF_QM,  KC_R,    KC_M,    KC_F,    KC_P,    KC_RSFT,
        KC_LCTL, KC_LOPT, KC_TAB,  MO(FIGS), KC_BSPC, KC_ENT,  KC_SPC,               MO(EDIT), MO(FUNC),  KC_NUBS, TD(TD_CAPS)
    ),

    [FIGS] = LAYOUT_ortho_4x12_2u_right(
        // numbers and symbols
        _______, KC_AMPR, KC_DLR,  KC_LCBR, KC_RCBR, KC_CIRC, KC_GRV,  KC_7,    KC_8,    KC_9,    KC_BSLS, KC_PIPE,
        _______, KC_EQL,  KC_ASTR, KC_LBRC, KC_RBRC, _______, _______, KC_4,    KC_5,    KC_6,    KC_SLSH, KC_TILD,
        _______, KC_AT,   KC_HASH, KC_LT,   KC_GT,   _______, KC_PLUS, KC_1,    KC_2,    KC_3,    KC_PERC, _______,
        _______, _______, _______, _______, _______, _______, _______,              KC_0,    _______, QK_LEAD, GL_LOCK
    ),

    [EDIT] = LAYOUT_ortho_4x12_2u_right(
        // navigation and editing
        _______, KC_UNDO, KC_CUT,  KC_COPY, KC_PSTE, XXXXXXX, XXXXXXX, KC_HOME, KC_UP,   KC_END,  KC_PGUP, NEXTWIN,
        CM_CMD,  CM_CTL,  CM_SFT,  CM_OPT,  CM_HYPR, XXXXXXX, XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN, NEXTTAB,
        _______, SELLINE, SELWORD, INDENT,  OUTDENT, XXXXXXX, XXXXXXX, SWTCH,   XXXXXXX, XXXXXXX, COMMENT, _______,
        _______, _______, _______, _______, KC_DEL,  _______, _______,              _______, _______, _______, GL_LOCK
    ),

    [FUNC] = LAYOUT_ortho_4x12_2u_right(
        // miscellaneous functions
        TD(TD_BOOT), KC_EJCT, KC_MUTE, KC_VOLD, KC_VOLU, XXXXXXX, XXXXXXX, KC_F1,   KC_F2,   KC_F3,   KC_F4,   XXXXXXX,
        _______, KC_PSCR, KC_SCRL, KC_PAUS, XXXXXXX, XXXXXXX, XXXXXXX, KC_F5,   KC_F6,   KC_F7,   KC_F8,   XXXXXXX,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, QK_REP,  XXXXXXX, XXXXXXX, KC_F9,   KC_F10,  KC_F11,  KC_F12,  _______,
        _______, _______, _______, _______, _______, _______, _______,              _______, _______, _______, _______
    ),
};


// The bottom-right corner: one tap toggles Caps Word, two taps turn on Caps
// Message (the caps_message module: Caps Lock until Enter), three taps Caps
// Lock. While either of those two is on, one tap turns it off. The dance ends at
// once when another key goes down, so the letter after the taps is already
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
    if (host_keyboard_led_state().caps_lock) {
        caps_message_off();  // turns off a plain Caps Lock too
    } else if (state->count >= 3) {
        tap_code(KC_CAPS);
    } else if (state->count == 2) {
        caps_message_on();
    } else if (caps_word_was_on) {
        caps_word_off();
    } else {
        caps_word_on();
    }
}

// Func+Esc: exactly three taps for the bootloader, anything else does nothing
void boot_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 3) {
        reset_keyboard();
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_CAPS] = ACTION_TAP_DANCE_FN(caps_finished),
    [TD_BOOT] = ACTION_TAP_DANCE_FN(boot_finished),
};


// Engram 2.0's Shift pairs: what the six middle keys type with Shift held.
// The custom_shift_keys module (keymap.json) does the work; with Ctrl, Opt or
// Cmd also held the key goes out as it is (CUSTOM_SHIFT_KEYS_NEGMODS, config.h)
const custom_shift_key_t custom_shift_keys[] = {
    {LMFAO_Q, KC_LPRN},  // ' (  (a tap; a hold is lmfao)
    {ROFL_DQ, KC_RPRN},  // " )  (a tap; a hold is rofl)
    {LMAO_CM, KC_SCLN},  // , ;  (a tap; a hold is lmao)
    {LOL_DOT, KC_COLN},  // . :  (a tap; a hold is lol)
    {WTF_QM,  KC_EXLM},  // ? !  (a tap; a hold is wtf)
};


// While the app switcher is open, the Edit arrows move through it instead of
// opening the highlighted app (SWITCHER_ENABLE_SECONDARY_KEYS, config.h)
SWITCHER_SECONDARY_KEYS(
    {KC_LEFT,  KC_LEFT},
    {KC_RIGHT, KC_RIGHT},
    {KC_UP,    KC_UP},
    {KC_DOWN,  KC_DOWN},
);


// Caps on Figs or Edit locks that layer: hold Figs, tap Caps, and Figs stays on.
// While a layer is locked, holding its key shows the base layer, Caps
// included: Figs+Caps, H, Figs+H types 4h. Caps again unlocks. Func can't be
// locked: GL_LOCK passes over it, so Edit+Func+Caps locks Edit, and Func+Caps
// unlocks. With Edit locked, Func still gives Func, which sits above Edit.
bool is_gorilla_excluded(uint8_t layer) {
    return layer != FIGS && layer != EDIT;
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


// Shift makes Backspace and Edit's Delete take a whole word: Opt+Backspace and
// Opt+Delete on macOS, Ctrl on any other host. Shift itself is not sent. With
// Ctrl, Opt or Cmd also held the key goes out as it is.
static bool process_word_delete(uint16_t keycode, keyrecord_t *record) {
    static uint16_t word_delete = KC_NO;  // what the held key sent

    if (!record->event.pressed) {
        if (word_delete == KC_NO) {
            return true;
        }
        unregister_code16(word_delete);
        word_delete = KC_NO;
        return false;
    }

    const uint8_t mods = get_mods();
    if (!(mods & MOD_MASK_SHIFT) || (mods & ~MOD_MASK_SHIFT)) {
        return true;
    }
    word_delete = host_is_apple() ? LOPT(keycode) : LCTL(keycode);
    del_oneshot_mods(MOD_MASK_SHIFT);  // xcase's camelCase leaves one after a space
    unregister_mods(MOD_MASK_SHIFT);
    register_code16(word_delete);
    set_mods(mods);  // Shift is still held for the next key
    return false;
}

// Edit+Q is the next tab, and Shift makes it the previous one. On macOS that
// is Cmd+Shift+] and Cmd+Shift+[, which go by the order of the tabs in
// browsers, terminals and code editors; tapping Ctrl+Tab can jump between the
// last two instead. Any other host gets Ctrl+Tab, which Shift turns back.
static bool process_next_tab(keyrecord_t *record) {
    static uint16_t shortcut = KC_NO;  // what the held key sent

    if (record->event.pressed) {
        caps_word_off();  // it never sees a key handled here
        const bool back = get_mods() & MOD_MASK_SHIFT;
        shortcut = !host_is_apple() ? LCTL(KC_TAB) : back ? LSG(KC_LBRC) : LSG(KC_RBRC);
        register_code16(shortcut);
    } else {
        unregister_code16(shortcut);
    }
    return false;
}

// Undo, Cut, Copy and Paste: hosts ignore the HID keys, so send the shortcuts,
// Cmd+Z X C V on macOS and Ctrl+Z X C V on any other host. Shift held with Undo
// adds to it, so Shift+Undo is Redo (Cmd+Shift+Z).
static bool process_edit_shortcut(uint16_t keycode, keyrecord_t *record) {
    uint16_t shortcut = keycode == KC_UNDO ? KC_Z : keycode == KC_CUT ? KC_X : keycode == KC_COPY ? KC_C : KC_V;
    shortcut = host_is_apple() ? LCMD(shortcut) : LCTL(shortcut);
    if (record->event.pressed) {
        register_code16(shortcut);
    } else {
        unregister_code16(shortcut);
    }
    return false;
}

// macOS only scrolls for Home and End, so there they are Cmd+Left and Cmd+Right,
// the start and end of the line, and Shift selects up to it. With Ctrl, Opt or
// Cmd also held the key goes out as it is.
static bool process_line_edge(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || !host_is_apple() || (get_mods() & ~MOD_MASK_SHIFT)) {
        return true;
    }
    caps_word_off();                   // it never sees a key handled here
    del_oneshot_mods(MOD_MASK_SHIFT);  // xcase's camelCase leaves one after a space
    tap_code16(LCMD(keycode == KC_HOME ? KC_LEFT : KC_RGHT));
    return false;
}

// On macOS Print Screen, Scroll Lock and Pause are the screenshot shortcuts
// Cmd+Shift+3, 4 and 5: whole screen, selection, toolbar. Any other host gets
// the keys, and so does macOS while Edit is held too, for a VM or a remote
// session. Only the press is taken: a release always goes through, so a real key
// is still released if a layer key comes up first.
static bool process_screenshot(uint16_t keycode, keyrecord_t *record) {
    if (!record->event.pressed || !host_is_apple() || IS_LAYER_ON(EDIT)) {
        return true;
    }
    tap_code16(keycode == KC_PSCR ? LSG(KC_3) : keycode == KC_SCRL ? LSG(KC_4) : LSG(KC_5));
    return false;
}

// The word each of the six keys types when held
static const char *laugh_word(uint16_t keycode) {
    switch (keycode) {
        case LMFAO_Q:
            return "lmfao";
        case ROFL_DQ:
            return "rofl";
        case LMAO_CM:
            return "lmao";
        case LOL_DOT:
            return "lol";
        case OOF_MIN:
            return "oof";
    }
    return "wtf";
}

// A tap of `?`: QMK would send its `/`. Neither the Leader nor Caps Word sees a
// key handled here, so this does what they did with the plain key: a Leader
// sequence takes it, which keeps Leader, x, c, ? as xcase with `?` between the
// words, and anywhere else it ends Caps Word and is typed.
static void tap_question(void) {
    if (leader_sequence_active() && !leader_sequence_timed_out()) {
        if (!leader_sequence_add(KC_QUES)) {
            leader_end();  // sequence full: end it, as the leader does
        }
        return;
    }
    caps_word_off();
    tap_code16(KC_QUES);
}

// `'` held types "lmfao", `"` "rofl", `,` "lmao", `.` "lol", `-` "oof" and `?`
// "wtf", once, when LAUGH_TERM runs out; a tap types the key, or with Shift its
// pair (custom_shift_keys, a module, runs first; `-` has QMK's own `_`). Shift
// held with the hold gives capitals. The release is taken too, so the unused
// layer is never touched.
static bool process_laugh(uint16_t keycode, keyrecord_t *record) {
    if (record->tap.count) {
        if (keycode != ROFL_DQ && keycode != WTF_QM) {
            return true;  // a tap: QMK sends the key
        }
        if (record->event.pressed) {
            if (keycode == ROFL_DQ) {
                tap_code16(KC_DQUO);  // QMK would send its `'`
            } else {
                tap_question();
            }
        }
        return false;
    }
    if (record->event.pressed) {
        caps_word_off();  // it never sees a key handled here
        send_string(laugh_word(keycode));
    }
    return false;
}

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LMFAO_Q:
        case ROFL_DQ:
        case LMAO_CM:
        case LOL_DOT:
        case OOF_MIN:
        case WTF_QM:
            return LAUGH_TERM;
    }
    return TAPPING_TERM;
}

// The leader's sequence so far (quantum/leader.c)
extern uint16_t leader_sequence[];
extern uint8_t  leader_sequence_size;

// Leader, x, c, Caps: the leader would store the tap dance, which it drops as a
// layer key, so give it Caps Lock in its place. xcase then toggles Caps Lock for
// each space. The release is taken too, so the tap dance never sees the key.
static bool process_leader_caps(keyrecord_t *record) {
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

// Hands each key that needs more than its keycode to its function above, which
// returns false when it has handled the key (see process_record_user in
// users/ohshitgorillas/ohshitgorillas.c)
bool process_record_keymap(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case KC_BSPC:
        case KC_DEL:
            return process_word_delete(keycode, record);

        case NEXTTAB:
            return process_next_tab(record);

        case KC_UNDO:
        case KC_CUT:
        case KC_COPY:
        case KC_PSTE:
            return process_edit_shortcut(keycode, record);

        case KC_HOME:
        case KC_END:
            return process_line_edge(keycode, record);

        case KC_PSCR:
        case KC_SCRL:
        case KC_PAUS:
            return process_screenshot(keycode, record);

        case TD(TD_CAPS):
            return process_leader_caps(record);

        case LMFAO_Q:
        case ROFL_DQ:
        case LMAO_CM:
        case LOL_DOT:
        case OOF_MIN:
        case WTF_QM:
            return process_laugh(keycode, record);
    }
    return true;
}


// Lighting off except to show which caps mode is on, each at full brightness:
// blue for Caps Word, cyan for Caps Message, white for Caps Lock.
void keyboard_post_init_user(void) {
#ifdef RGBLIGHT_ENABLE
    if (rgblight_is_enabled()) {
        rgblight_disable();
    }
#endif
}

static void show_caps_light(bool caps_lock, bool caps_word) {
#ifdef RGBLIGHT_ENABLE
    if (!caps_lock && !caps_word) {
        rgblight_disable_noeeprom();
        return;
    }
    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    if (!caps_lock) {
        rgblight_sethsv_noeeprom(170, 255, RGBLIGHT_LIMIT_VAL);  // blue
    } else if (is_caps_message_on()) {
        rgblight_sethsv_noeeprom(128, 255, RGBLIGHT_LIMIT_VAL);  // cyan
    } else {
        rgblight_sethsv_noeeprom(0, 0, RGBLIGHT_LIMIT_VAL);  // white
    }
#endif
}

// Sounds. A caps mode plays as many rising notes as the taps that turn it on:
// one for Caps Word, two for Caps Message, three for Caps Lock. Turning one off
// plays two falling notes. The Leader key ticks, then a sequence it knows
// rises and one it does not falls low.
#ifdef AUDIO_ENABLE
static float caps_word_song[][2]    = SONG(S__NOTE(_E6));
static float caps_message_song[][2] = SONG(S__NOTE(_E6), S__NOTE(_A6));
static float caps_lock_song[][2]    = SONG(S__NOTE(_E6), S__NOTE(_A6), S__NOTE(_E7));
static float caps_off_song[][2]     = SONG(S__NOTE(_A6), S__NOTE(_E6));
static float leader_song[][2]       = SONG(T__NOTE(_D6));
static float leader_known_song[][2] = SONG(S__NOTE(_D6), S__NOTE(_A6));
static float leader_none_song[][2]  = SONG(S__NOTE(_D5), S__NOTE(_A4));
#endif

// QMK calls this when the computer turns Caps Lock on or off
bool led_update_user(led_t led_state) {
    static bool caps_lock_was_on = false;

    show_caps_light(led_state.caps_lock, is_caps_word_on());
#ifdef AUDIO_ENABLE
    if (led_state.caps_lock && !caps_lock_was_on) {
        if (is_caps_message_on()) {
            PLAY_SONG(caps_message_song);
        } else {
            PLAY_SONG(caps_lock_song);
        }
    } else if (!led_state.caps_lock && caps_lock_was_on) {
        PLAY_SONG(caps_off_song);
    }
#endif
    caps_lock_was_on = led_state.caps_lock;
    return true;
}

// QMK calls this when Caps Word turns on or off
void caps_word_set_user(bool active) {
    show_caps_light(host_keyboard_led_state().caps_lock, active);
#ifdef AUDIO_ENABLE
    if (active) {
        PLAY_SONG(caps_word_song);
    } else {
        PLAY_SONG(caps_off_song);
    }
#endif
}

// QMK calls this when the Leader key is pressed
void leader_start_user(void) {
#ifdef AUDIO_ENABLE
    PLAY_SONG(leader_song);
#endif
}

// The shared Leader list calls this when a sequence ends (see leader_end_user
// in users/ohshitgorillas/ohshitgorillas.c)
void leader_end_keymap(bool matched) {
#ifdef AUDIO_ENABLE
    if (matched) {
        PLAY_SONG(leader_known_song);
    } else {
        PLAY_SONG(leader_none_song);
    }
#endif
}

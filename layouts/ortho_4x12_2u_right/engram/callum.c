#include "callum.h"

#define CALLUM_KEYS (CALLUM_SAFE_RANGE - CM_CMD)

enum callum_state {
    IDLE,       // up, doing nothing
    HELD,       // down, no other key pressed yet
    HELD_USED,  // down, and another key was pressed: a plain modifier
    QUEUED,     // tapped: stays down, waiting for the next key
    APPLIED,    // the next key is down with it; lets go when that key comes up
};

static uint8_t state[CALLUM_KEYS];
static uint8_t sent[CALLUM_KEYS];  // the modifiers each key is holding down now

// The modifiers a Callum key holds. A host that is not macOS has Ctrl and
// GUI swapped (OSG_OS_SWAP_CTL_GUI), as the plain modifier keys do.
static uint8_t callum_mods(uint16_t keycode) {
    const bool swap = keymap_config.swap_lctl_lgui;
    switch (keycode) {
        case CM_CMD:  return MOD_BIT(swap ? KC_LCTL : KC_LGUI);
        case CM_CTL:  return MOD_BIT(swap ? KC_LGUI : KC_LCTL);
        case CM_OPT:  return MOD_BIT(KC_LALT);
        case CM_SFT:  return MOD_BIT(KC_LSFT);
        case CM_HYPR: return MOD_BIT(KC_LCTL) | MOD_BIT(KC_LALT) | MOD_BIT(KC_LGUI) | MOD_BIT(KC_LSFT);
    }
    return 0;
}

static void hold(uint8_t i, uint16_t keycode) {
    sent[i]  = callum_mods(keycode);
    state[i] = HELD;
    register_mods(sent[i]);
}

static void let_go(uint8_t i) {
    // keep any modifier another Callum key is still holding (Hyper and Shift)
    uint8_t others = 0;
    for (uint8_t j = 0; j < CALLUM_KEYS; j++) {
        if (j != i) {
            others |= sent[j];
        }
    }
    unregister_mods(sent[i] & ~others);
    sent[i]  = 0;
    state[i] = IDLE;
}

// Keys that do not use up a waiting mod
static bool passes_by(uint16_t keycode) {
    return IS_MODIFIER_KEYCODE(keycode) || IS_QK_MOMENTARY(keycode);
}

bool process_callum(uint16_t keycode, keyrecord_t *record) {
    const bool pressed = record->event.pressed;

    // a Callum key itself
    if (keycode >= CM_CMD && keycode < CALLUM_SAFE_RANGE) {
        const uint8_t i = keycode - CM_CMD;
        if (pressed) {
            if (state[i] == IDLE) {
                hold(i, keycode);
            } else {
                let_go(i);  // a second tap cancels
            }
        } else if (state[i] == HELD) {
            state[i] = QUEUED;
        } else if (state[i] == HELD_USED) {
            let_go(i);
        }
        return false;
    }

    if (passes_by(keycode)) {
        return true;
    }

    // any other key
    for (uint8_t i = 0; i < CALLUM_KEYS; i++) {
        if (pressed && state[i] == HELD) {
            state[i] = HELD_USED;
        } else if (pressed && state[i] == QUEUED) {
            state[i] = APPLIED;
        } else if (state[i] == APPLIED) {
            // the key it was for came up, or a second key went down
            let_go(i);
        }
    }
    return true;
}

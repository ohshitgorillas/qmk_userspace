#pragma once

// caps word
#define DOUBLE_TAP_SHIFT_TURNS_ON_CAPS_WORD

// tap-hold
#define CHORDAL_HOLD
#define FLOW_TAP_TERM 100
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY
#define TAPPING_TERM_PER_KEY
#define RETRO_TAPPING_PER_KEY

// leader
#define LEADER_NO_TIMEOUT
#define LEADER_TIMEOUT 400

// using fewer than 8 layers
#define LAYER_STATE_8BIT

// RGB underglow: leave out the four animations the Al.6's Bastion60 PCB
// builds in (an #undef saves flash only for an animation the board turns on)
#undef RGBLIGHT_EFFECT_RAINBOW_MOOD
#undef RGBLIGHT_EFFECT_RAINBOW_SWIRL
#undef RGBLIGHT_EFFECT_STATIC_GRADIENT
#undef RGBLIGHT_EFFECT_TWINKLE

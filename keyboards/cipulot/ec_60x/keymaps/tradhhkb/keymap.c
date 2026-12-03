/*
 * Traditional HHKB keymap on a Cipulot EC60X SE
 *
 * The shared keymap in layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb is
 * written for LAYOUT_60_ansi_tsangan_split_bs_rshift, which the EC60X does
 * not offer. This file defines that macro over the board's LAYOUT_all (see
 * the board's matrix_diagram.md), then includes the shared keymap.
 *
 *   row 0  0D = \          0E = `
 *   row 1  1D = Backspace (1.5u)
 *   row 2  2D = Enter
 *   row 3  30 = LShift (2.25u)   3C = RShift (1.75u)   3E = Fn
 *   row 4  41 = Alt   42 = GUI   46 = Space   then the right GUI and Alt
 *
 * The right GUI and Alt sit on different pads in the two cases this PCB is
 * built into:
 *
 *   HHKB Pro Classic Type-S (this keymap)     6u Space   4A = GUI   4B = Alt
 *   Frog Mini EC (keymap tradhhkb_frogmini)   7u Space   4B = GUI   4C = Alt
 *
 * tradhhkb_frogmini sets TRADHHKB_BOTTOM_ROW_7U and includes this file. Pads
 * the plate never populates get KC_NO, except 3D, which repeats Right Shift.
 */

#include QMK_KEYBOARD_H

// the pads 4A, 4B and 4C, given the tsangan layout's right GUI and Alt
#ifdef TRADHHKB_BOTTOM_ROW_7U
#    define EC60X_4A(gui, alt) KC_NO
#    define EC60X_4B(gui, alt) gui
#    define EC60X_4C(gui, alt) alt
#else
#    define EC60X_4A(gui, alt) gui
#    define EC60X_4B(gui, alt) alt
#    define EC60X_4C(gui, alt) KC_NO
#endif

// clang-format off
#define LAYOUT_60_ansi_tsangan_split_bs_rshift( \
    k00, k01, k02, k03, k04, k05, k06, k07, k08, k09, k0A, k0B, k0C, k0D, k0E, \
    k10, k11, k12, k13, k14, k15, k16, k17, k18, k19, k1A, k1B, k1C, k1D,      \
    k20, k21, k22, k23, k24, k25, k26, k27, k28, k29, k2A, k2B,      k2D,      \
    k30,      k32, k33, k34, k35, k36, k37, k38, k39, k3A, k3B, k3C, k3E,      \
    k40, k41, k42,                k46,                k4B, k4C, k4D            \
) LAYOUT_all( \
    k00, k01, k02, k03, k04, k05, k06, k07, k08, k09, k0A, k0B, k0C, k0D, k0E,   \
    k10, k11, k12, k13, k14, k15, k16, k17, k18, k19, k1A, k1B, k1C, k1D, KC_NO, \
    k20, k21, k22, k23, k24, k25, k26, k27, k28, k29, k2A, k2B, KC_NO, k2D,      \
    k30, KC_NO, k32, k33, k34, k35, k36, k37, k38, k39, k3A, k3B, k3C, k3C, k3E, \
    k40, k41, k42, KC_NO, k46, KC_NO, EC60X_4A(k4B, k4C), EC60X_4B(k4B, k4C), EC60X_4C(k4B, k4C), k4D \
)
// clang-format on

#include "../../../../../layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c"

/*
 * Caps lock indicator
 *
 * The stock HHKB lights a lamp behind the case's indicator window by - and =
 * while caps lock is on. The EC60X has no such lamp, but its RGBlight strip
 * shines through the same window. Here the strip stays dark, and caps lock
 * turns the LEDs under the window white at full brightness, the brightest
 * color the strip makes (blue alone barely shows through). The Frog Mini EC
 * build shares this: no underglow, and the strip lights only for caps lock.
 *
 * Built with CAPS_LED_PROBE, each caps lock press lights one LED instead,
 * stepping 0, 1, 2 ... along the strip, and prints its index to qmk console,
 * to find the CAPS_LED_FIRST and CAPS_LED_COUNT the window needs.
 */

#ifndef CAPS_LED_PROBE

static const rgblight_segment_t PROGMEM caps_indicator[] = RGBLIGHT_LAYER_SEGMENTS({CAPS_LED_FIRST, CAPS_LED_COUNT, HSV_WHITE});

static const rgblight_segment_t *const PROGMEM caps_indicator_layers[] = RGBLIGHT_LAYERS_LIST(caps_indicator);

void keyboard_post_init_user(void) {
    rgblight_layers = caps_indicator_layers;
    rgblight_disable_noeeprom();
}

bool led_update_user(led_t led_state) {
    rgblight_set_layer_state(0, led_state.caps_lock);
    return true;
}

#else // CAPS_LED_PROBE

static uint8_t probe_led  = RGBLIGHT_LED_COUNT - 1;
static bool    probe_caps = false;

void keyboard_post_init_user(void) {
    rgblight_enable_noeeprom();
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    rgblight_sethsv_noeeprom(HSV_OFF);
}

bool led_update_user(led_t led_state) {
    if (led_state.caps_lock == probe_caps) {
        return true;
    }
    probe_caps = led_state.caps_lock;
    if (probe_caps) {
        probe_led = (probe_led + 1) % RGBLIGHT_LED_COUNT;
        rgblight_sethsv_at(HSV_WHITE, probe_led);
        uprintf("caps probe: LED %u of 0-%u\n", probe_led, RGBLIGHT_LED_COUNT - 1);
    } else {
        rgblight_setrgb_at(RGB_OFF, probe_led);
    }
    return true;
}

#endif // CAPS_LED_PROBE

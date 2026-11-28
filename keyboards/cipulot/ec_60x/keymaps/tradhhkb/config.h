#pragma once

// shared traditional HHKB settings
#include "../../../../../layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/config.h"

// caps lock indicator on the RGBlight strip (see keymap.c): a lighting layer
// draws over the strip even while RGBlight itself is switched off
#define RGBLIGHT_LAYERS
#define RGBLIGHT_LAYERS_OVERRIDE_RGB_OFF

// LEDs that shine through the HHKB's indicator window by - and =, as found
// with the probe build (qmk compile ... -e CAPS_LED_PROBE=yes)
#ifndef CAPS_LED_FIRST
#    define CAPS_LED_FIRST 0
#endif
#ifndef CAPS_LED_COUNT
#    define CAPS_LED_COUNT RGBLIGHT_LED_COUNT
#endif

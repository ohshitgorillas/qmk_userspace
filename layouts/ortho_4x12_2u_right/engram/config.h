/* Copyright 2015-2023 Jack Humbert
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#ifdef AUDIO_ENABLE
#    define STARTUP_SONG SONG(PLANCK_SOUND)
// #define STARTUP_SONG SONG(NO_SOUND)

#    define DEFAULT_LAYER_SONGS \
        { SONG(QWERTY_SOUND), SONG(COLEMAK_SOUND), SONG(DVORAK_SOUND) }
#endif

/*
 * MIDI options
 */

/* enable basic MIDI features:
   - MIDI notes can be sent when in Music mode is on
*/

#define MIDI_BASIC

/* enable advanced MIDI features:
   - MIDI notes can be added to the keymap
   - Octave shift and transpose
   - Virtual sustain, portamento, and modulation wheel
   - etc.
*/
// #define MIDI_ADVANCED

/*
 * Encoder options
 */
// #define PLANCK_ENCODER_SETTLE_PIN_STATE_DELAY 20
// #define ENCODER_MAP_KEY_DELAY 10
// #define ENCODER_RESOLUTION 4

// OS awareness: one base layer written with macOS mods; any other host swaps
// Ctrl and GUI, so Cmd is Ctrl and Ctrl is Win
// (see users/ohshitgorillas/ohshitgorillas.c)
#define OSG_OS_SWAP_CTL_GUI

// Engram's Shift pairs apply with Shift alone, not in a shortcut
#define CUSTOM_SHIFT_KEYS_NEGMODS (MOD_MASK_CTRL | MOD_MASK_ALT | MOD_MASK_GUI)

// Switcher (dave-thompson/switcher, keymap.json): the key on Edit opens the
// macOS app switcher (Cmd+Tab), and the Edit arrows move through it
#define SWITCHER_MACOS_APP_SWITCHER
#define SWITCHER_ENABLE_SECONDARY_KEYS

// The longest wait between taps of the Caps key, the only tap dance. Another
// key ends the wait at once.
#define TAPPING_TERM 300

// `'`, `"`, `,`, `.`, `-` and `?` held this long type "lmfao", "rofl", "lmao",
// "lol", "oof" and "wtf" (keymap.c). A tap of any of them goes out on release. A hold right after a
// tap is still a hold, not a repeat of the key.
#define TAPPING_TERM_PER_KEY
#define LAUGH_TERM 350
#define QUICK_TAP_TERM 0

// leader
#define LEADER_TIMEOUT 350
#define LEADER_NO_TIMEOUT

// zelda treasure tune
#undef STARTUP_SONG

#define ZELDA_TREASURE \
    Q__NOTE(_A4), \
    Q__NOTE(_AS4), \
    Q__NOTE(_B4), \
    HD_NOTE(_C5)

// Set it as the startup sound
#define STARTUP_SONG SONG(ZELDA_TREASURE)

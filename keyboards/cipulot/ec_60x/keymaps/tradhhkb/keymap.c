/*
 * Traditional HHKB keymap on an HHKB Pro Classic Type-S with a Cipulot EC60X SE
 *
 * The shared keymap in layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb is
 * written for LAYOUT_60_ansi_tsangan_split_bs_rshift, which the EC60X does
 * not offer. This file defines that macro over the board's LAYOUT_all, wired
 * as a true HHKB (see the board's matrix_diagram.md), then includes the
 * shared keymap.
 *
 *   row 0  0D = \          0E = `
 *   row 1  1D = Backspace (1.5u)
 *   row 2  2D = Enter
 *   row 3  30 = LShift (2.25u)   3C = RShift (1.75u)   3E = Fn
 *   row 4  41 = Alt   42 = GUI   46 = Space (6u)   4A = GUI   4B = Alt
 *
 * The tsangan layout's right GUI and Alt (its 4B and 4C) land on the EC60X's
 * 4A and 4B. Pads an HHKB plate never populates get KC_NO, except 3D, which
 * repeats Right Shift.
 */

#include QMK_KEYBOARD_H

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
    k40, k41, k42, KC_NO, k46, KC_NO, k4B, k4C, KC_NO, k4D                       \
)
// clang-format on

#include "../../../../../layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb/keymap.c"

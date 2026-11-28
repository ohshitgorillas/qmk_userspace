TRADHHKB_DIR := $(QMK_USERSPACE)/layouts/60_ansi_tsangan_split_bs_rshift/tradhhkb

# shared traditional HHKB features
include $(TRADHHKB_DIR)/rules.mk

# no Cipulot EC board builds with LTO; keep the EC scanning code as upstream compiles it
LTO_ENABLE = no

# the shared autocorrect_data.h
VPATH += $(TRADHHKB_DIR)

# VIA, which also brings in Cipulot's EC tuning (actuation, rapid trigger, calibration)
VIA_ENABLE = yes

# one-off probe build to find the LEDs under the caps indicator window:
#   qmk compile -kb cipulot/ec_60x -km tradhhkb -e CAPS_LED_PROBE=yes
ifeq ($(strip $(CAPS_LED_PROBE)), yes)
    OPT_DEFS += -DCAPS_LED_PROBE
endif

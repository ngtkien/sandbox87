VIA_ENABLE = yes
VIAL_ENABLE = yes
QMK_SETTINGS = yes
TAP_DANCE_ENABLE = yes
KEY_OVERRIDE_ENABLE = yes
COMBO_ENABLE = yes
# Reserve QMK's input-only console HID endpoint for layer reports, not debug output.
CONSOLE_ENABLE = yes
OPT_DEFS += -DNO_PRINT
SRC += lighting.c layer_status.c

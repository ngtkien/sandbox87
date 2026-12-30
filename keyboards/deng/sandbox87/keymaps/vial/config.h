// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#ifdef VIAL_INSECURE
#    error "SandBox87 requires Vial's physical unlock combo"
#endif

// New identity for this port. Unlock with physical Esc + Backspace.
#define VIAL_KEYBOARD_UID {0x43, 0x34, 0x86, 0x89, 0xB1, 0xA0, 0xFA, 0x1D}
#define VIAL_UNLOCK_COMBO_ROWS {0, 1}
#define VIAL_UNLOCK_COMBO_COLS {0, 14}

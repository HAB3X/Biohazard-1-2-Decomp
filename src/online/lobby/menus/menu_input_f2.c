/* FILE 2 ONLY | online > lobby > menus > menu_input_f2.c */
/* NETWK.BIN, File 2: whether a menu button is held, on the pad or on the keyboard (File 1's
   test_requested_held_menu_input_mask only reads the pad).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "online_lobby_menus_f2_decls.h"
#include "menu_input_f2_decls.h"

/* test_requested_held_menu_input_mask: says whether a menu button is being held, on the controller or on a USB
   keyboard.

   In: mask, the button or buttons asked about (the game's button bits). Out: 1 when one of them is held on the
   controller, or when the keyboard key that stands for the button is down; else 0. The keys: Return for confirm
   (0x20), Escape for cancel (0x10), the arrow keys for the directions (left 0x4, right 0x8, up 0x1, down 0x2, and
   the same from the stick), and Page Down (0x800), Page Up (0x400), End (0x80), Home (0x40), F1 (0x8000) and F2
   (0x100).

   @bug: only the first button of the mask, in the order of the tests below, is tried against the keyboard. A mask of
   two buttons (such as 0x30, confirm and cancel) never tests the second one's key, so Escape does nothing where the
   game asks for "confirm or cancel". File 1's input_pressed does the same.

   Games: File 2 only.
   Versions: Japanese. */
s32 test_requested_held_menu_input_mask(s32 mask) {
    if (gNetPad[0] & mask) {
        return 1;
    }
    if (mask & 0x20) {
        if (gNetUsbKey[0] == 0x28) {
            return 1;
        }
    } else if (mask & 0x10) {
        if (gNetUsbKey[0] == 0x29) {
            return 1;
        }
    } else if (mask & 0x40004) {
        if (gNetUsbKey[0] == 0x50) {
            return 1;
        }
    } else if (mask & 0x80008) {
        if (gNetUsbKey[0] == 0x4F) {
            return 1;
        }
    } else if (mask & 0x10001) {
        if (gNetUsbKey[0] == 0x52) {
            return 1;
        }
    } else if (mask & 0x20002) {
        if (gNetUsbKey[0] == 0x51) {
            return 1;
        }
    } else if (mask & 0x800) {
        if (gNetUsbKey[0] == 0x4E) {
            return 1;
        }
    } else if (mask & 0x400) {
        if (gNetUsbKey[0] == 0x4B) {
            return 1;
        }
    } else if (mask & 0x80) {
        if (gNetUsbKey[0] == 0x4D) {
            return 1;
        }
    } else if (mask & 0x40) {
        if (gNetUsbKey[0] == 0x4A) {
            return 1;
        }
    } else if (mask & 0x8000) {
        if (gNetUsbKey[0] == 0x3A) {
            return 1;
        }
    } else if (mask & 0x100) {
        if (gNetUsbKey[0] == 0x3B) {
            return 1;
        }
    }
    return 0;
}

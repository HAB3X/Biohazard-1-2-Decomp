/* FILE 2 ONLY | online > lobby > menus > menu_input_f2.c */
/* NETWK.BIN, File 2: whether a menu button is held, on the pad or on the keyboard (File 1's
   test_requested_held_menu_input_mask only reads the pad).
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "netwk_ver.h"
#include "capcom/types_4.h"
#include "online_lobby_menus_f2_decls.h"
#include "menu_input_f2_decls.h"

/* test_requested_held_menu_input_mask: says whether a menu button is being held, on the controller or on a USB
   keyboard.

   In: mask, the button or buttons asked about. Each button has its own number (confirm 0x20, cancel 0x10, and the ones
   below); several are asked about at once by adding their numbers, so 0x30 is confirm plus cancel. Out: 1 when one of
   them is held on the controller, or when the keyboard key that stands for the button is down; else 0. The keys: Return
   for confirm (0x20), Escape for cancel (0x10), the arrow keys for the directions (left 0x4, right 0x8, up 0x1, down
   0x2, and the same from the stick), and Page Down (0x800), Page Up (0x400), End (0x80), Home (0x40), F1 (0x8000) and
   F2 (0x100).
   Runs every frame a lobby menu or list waits for a held button (the main menu's cursor, the lists' scrolling and
   cursor repeat).
   Name: worked out from what it does (first given by a fan's label list).

   @bug: only the first button of the mask, in the order of the tests below, is tried against the keyboard. A mask of
   two buttons (such as 0x30, confirm and cancel) never tests the second one's key, so Escape does nothing where the
   game asks for "confirm or cancel". File 1's input_pressed does the same.

   Games: File 2 only.
   Versions: Japanese. */
s32 test_requested_held_menu_input_mask(s32 mask) {
    /* Held on the controller (gNetPad, this frame's held buttons). */
    if (gNetPad[0] & mask) {
        return 1;
    }
    /* Else the keyboard: the key for the first button asked about (gNetUsbKey, the key down this frame). The
       numbers are the keys' USB numbers (include/capcom/kbd.h names them: USB_KEY_ENTER is 0x28). */
    if (mask & F2_WEST(0x20, 0x10)) {
        if (gNetUsbKey[0] == 0x28) {  /* Return key */
            return 1;
        }
    } else if (mask & F2_WEST(0x10, 0x200)) {
        if (gNetUsbKey[0] == 0x29) {  /* Escape key */
            return 1;
        }
    } else if (mask & 0x40004) {
        if (gNetUsbKey[0] == 0x50) {  /* the left arrow key */
            return 1;
        }
    } else if (mask & 0x80008) {
        if (gNetUsbKey[0] == 0x4F) {  /* the right arrow key */
            return 1;
        }
    } else if (mask & 0x10001) {
        if (gNetUsbKey[0] == 0x52) {  /* the up arrow key */
            return 1;
        }
    } else if (mask & 0x20002) {
        if (gNetUsbKey[0] == 0x51) {  /* the down arrow key */
            return 1;
        }
    } else if (mask & 0x800) {
        if (gNetUsbKey[0] == 0x4E) {  /* Page Down key */
            return 1;
        }
    } else if (mask & 0x400) {
        if (gNetUsbKey[0] == 0x4B) {  /* Page Up key */
            return 1;
        }
    } else if (mask & 0x80) {
        if (gNetUsbKey[0] == 0x4D) {  /* End key */
            return 1;
        }
    } else if (mask & 0x40) {
        if (gNetUsbKey[0] == 0x4A) {  /* Home key */
            return 1;
        }
    } else if (mask & 0x8000) {
        if (gNetUsbKey[0] == 0x3A) {  /* F1 key */
            return 1;
        }
    } else if (mask & 0x100) {
        if (gNetUsbKey[0] == 0x3B) {  /* F2 key */
            return 1;
        }
    }
    return 0;
}

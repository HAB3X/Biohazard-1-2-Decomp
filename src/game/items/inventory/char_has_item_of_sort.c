/* BOTH GAMES | game > items > inventory > char_has_item_of_sort.c */
/* Items: does a character carry an item of a given sort?

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "char_has_item_of_sort_decls.h"
#include "enums/character.h"


/* Tells whether a character carries at least one item of a given sort.

   When it runs: the talk and event conditions use it (conditions.c), so a line of talk or an event can depend on what
   the character carries.
   In: o, the character; sel, the sort, 0 to 7. Out: 1 when it does; 0 when not. It looks through the character's four
   pockets and, for Yoko (who has a backpack), her 32 extra places as well. Each sort is a test of the on/off marks
   ("flags") of the item's row in the item table, and of its "becomes" number (the item it turns into):
        0  mark 1 on
        1  any of the marks 2, 0x400 and 0x800 on (0xC02)
        2  mark 4 on, and "becomes" has any of its four lowest marks on (becomes & 0xF)
        3  mark 4 on, and "becomes" has its mark 0x10 on
        4  mark 4 on, and none of those five marks of "becomes" on (becomes & 0x1F is 0)
        5  anything at all in the first extra place
        6  any of the marks 8 and 0x200 on (0x208)
        7  mark 0x10 on
   Which kinds of item (herbs, keys, weapons...) each flag stands for is not checked yet.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Char_HasItemOfSort(DrawObjFull *o, s8 sel) {
    s32 ret = 0;
    s32 i;
    u8 slot;

    switch (sel) {
    case 0:
        for (i = 0; i < 4; i++) {
            if (o->items[i] != 0 && ItemSlot_TestFlags(o->items[i], 1)) {
                ret = 1;
                break;
            }
        }
        if (o->character == CHARACTER_YOKO) {
            for (i = 0; i < 32; i++) {
                if (o->extraItems[i] != 0 && ItemSlot_TestFlags(o->extraItems[i], 1)) {
                    ret = 1;
                    break;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            if (o->items[i] != 0 && ItemSlot_TestFlags(o->items[i], 0xC02)) {
                ret = 1;
                break;
            }
        }
        if (o->character == CHARACTER_YOKO) {
            for (i = 0; i < 32; i++) {
                if (o->extraItems[i] != 0 && ItemSlot_TestFlags(o->extraItems[i], 0xC02)) {
                    ret = 1;
                    break;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < 4; i++) {
            slot = o->items[i];
            if (slot != 0 && ItemSlot_TestFlags(slot, 4) && (ItemSlot_GetInfo(slot)->becomes & 0xF)) {
                ret = 1;
                break;
            }
        }
        /* @bug (the original's): the test asks for a character who is Yoko and Cindy at once, which is never true, so
           sort 2 never looks in the extra places. */
        if (o->character == CHARACTER_YOKO && o->character == CHARACTER_CINDY) {
            for (i = 0; i < 32; i++) {
                slot = o->extraItems[i];
                if (slot != 0 && ItemSlot_TestFlags(slot, 4) && (ItemSlot_GetInfo(slot)->becomes & 0xF)) {
                    ret = 1;
                    break;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            slot = o->items[i];
            if (slot != 0 && ItemSlot_TestFlags(slot, 4) && (ItemSlot_GetInfo(slot)->becomes & 0x10)) {
                ret = 1;
                break;
            }
        }
        if (o->character == CHARACTER_YOKO) {
            for (i = 0; i < 32; i++) {
                slot = o->extraItems[i];
                if (slot != 0 && ItemSlot_TestFlags(slot, 4) && (ItemSlot_GetInfo(slot)->becomes & 0x10)) {
                    ret = 1;
                    break;
                }
            }
        }
        break;
    case 4:
        for (i = 0; i < 4; i++) {
            slot = o->items[i];
            if (slot != 0 && ItemSlot_TestFlags(slot, 4) && !(ItemSlot_GetInfo(slot)->becomes & 0x1F)) {
                ret = 1;
                break;
            }
        }
        if (o->character == CHARACTER_YOKO) {
            for (i = 0; i < 32; i++) {
                slot = o->extraItems[i];
                if (slot != 0 && ItemSlot_TestFlags(slot, 4) && !(ItemSlot_GetInfo(slot)->becomes & 0x1F)) {
                    ret = 1;
                    break;
                }
            }
        }
        break;
    case 5:
        if (o->extraItems[0] != 0) {
            ret = 1;
        }
        break;
    case 6:
        for (i = 0; i < 4; i++) {
            if (o->items[i] != 0 && ItemSlot_TestFlags(o->items[i], 0x208)) {
                ret = 1;
                break;
            }
        }
        if (o->character == CHARACTER_YOKO) {
            for (i = 0; i < 32; i++) {
                if (o->extraItems[i] != 0 && ItemSlot_TestFlags(o->extraItems[i], 0x208)) {
                    ret = 1;
                    break;
                }
            }
        }
        break;
    case 7:
        for (i = 0; i < 4; i++) {
            if (o->items[i] != 0 && ItemSlot_TestFlags(o->items[i], 0x10)) {
                ret = 1;
                break;
            }
        }
        if (o->character == CHARACTER_YOKO) {
            for (i = 0; i < 32; i++) {
                if (o->extraItems[i] != 0 && ItemSlot_TestFlags(o->extraItems[i], 0x10)) {
                    ret = 1;
                    break;
                }
            }
        }
        break;
    }
    return ret;
}

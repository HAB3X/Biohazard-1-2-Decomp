/* BOTH GAMES | game > items > inventory > char_has_item_matching_selector.c */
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
#include "char_has_item_matching_selector_decls.h"
#include "enums/character.h"


/* Tells whether a character carries at least one item of a given sort.

   In: o, the character; sel, the sort, 0 to 7. Out: 1 when it does; 0 when not. It looks through the character's four
   pockets and, for Yoko (who has a backpack), her 32 extra places as well. The sorts, by the item's flags in the item
   table:
        0  flag 1
        1  any of flags 0xC02
        2  flag 4, and a low number (1 to 15) in its "becomes" value
        3  flag 4, and bit 0x10 of "becomes"
        4  flag 4, and neither of those
        5  anything at all in the first extra place
        6  any of flags 0x208
        7  flag 0x10
   (The comment this replaces names the sorts as herbs, medicines, keys, special items, weapons and ammunition; which
   number is which is not confirmed yet.)

   Games: Both games.
   Versions: Japanese. */
s32 Char_HasItemMatchingSelector(DrawObjFull *o, s8 sel) {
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

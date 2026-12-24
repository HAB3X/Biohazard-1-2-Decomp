/* BOTH GAMES | game > items > inventory > char_has_item_matching_selector.c */
/* Tests whether a character carries an item matching selector 0..7 across its four main slots (and Yoko's 32 extra
   slots when character == 6): herbs, medicines, keys, special items, weapons or ammo. */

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


/* Tests whether a character carries an item matching selector 0..7 across its four main slots (and Yoko's 32 extra
   slots when character == 6): herbs, medicines, keys, special items, weapons or ammo.
   Both games. */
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
        /* @bug: tests character == 6 && character == 7, which can never both be true. */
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

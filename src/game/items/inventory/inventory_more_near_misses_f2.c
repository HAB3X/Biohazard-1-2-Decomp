// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > items > inventory > inventory_more_near_misses_f2.c */
/* File 2's copies of two item-use functions: the junk parts combination and what using a weapon costs. Both rebuild
   the original.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "item.h"
#include "game.h"
#include "gamedecl.h"
#include "enums/item_id.h"
void ItemSlot_SetItem(void *slot, s32 item);
ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
u8 Char_FindItemSlot(DrawObjFull *obj, u16 a);
void func_00589360(u8 slot, DrawObjFull *who);

extern u8 gRuleBits[];

/* Combination kinds 18 and 19, the junk parts (File 2's copy of File 1's Combine_UseJunkParts): used on another
   item, they turn it into a new item; one of the junk parts is spent, and the last one goes.

   In: a, the item used (it must be the junk parts); b, the item that changes; c, what it becomes (below 0: no change).
   Out: 0 nothing happened; 1 it changed; 2 it changed and the junk parts are used up.
   Item 0x17 starts empty. The time bomb (0xA0) gets its fuse time: 600 frames, or 300 when the game runs at half rate.
   With the rule switch gRuleBits 1 on, the new item holds at least 1.
   Name: worked out from what it does; File 2's copy of Combine_UseJunkParts.

   Games: File 2 only.
   Versions: Japanese. */
s32 Combine_UseJunkPartsF2(ItemSlot *a, ItemSlot *b, s32 c) {
    s32 r = 0;
    s16 item;

    switch (a->itemId) {
    case ITEM_JUNK_PARTS:
        item = c;
        if (item >= 0) {
            ItemSlot_SetItem(b, c);
            r = 1;
            if (item == 0x17) {
                b->count = 0;
            } else if (item == 0xA0) {
                *(s16 *)b->unk26 = gOptionsHalfRate[0] != 0 ? 0x12C : 0x258;
            }
            if (gRuleBits[0] & 1) {
                if (b->count <= 0) {
                    b->count = 1;
                }
            }
            a->count--;
            if (a->count <= 0) {
                ItemSlot_UseUp(a->index);
                r = 2;
            }
        }
        break;
    }
    return r;
}

/* Takes the cost of one use off a carried weapon's count (File 2's copy of File 1's ItemSlot_TakeUseCost).

   What the player sees: the weapon's count goes down. For a weapon with flag 0x2000000 the cost is 4, or 2 when the
   character carries the lucky coin (never below 1 left). A weapon that changes when empty (flag 0x80000) and has fewer
   than 2 left becomes its next item (func_00589360).
   When the game runs it: from Item_UseOne, each time a character uses a weapon.
   In: a, the item slot; who, the character. Out: 3 when the weapon ran out and changed; 1 for items with flag
   0x1000000 or 0x100000; 2 otherwise. Nothing is spent, and the answer is 2, while bit 1 of the byte at 0x491366 (a
   rule switch, not named yet) is on.

   How the games differ: File 1's cost depends on the character (6 Mark, 2 David, 4 others); File 2's on the lucky
   coin.
   Name: worked out from what it does; File 2's copy of ItemSlot_TakeUseCost.

   Games: File 2 only.
   Versions: Japanese. */
s32 ItemSlot_TakeUseCostF2(ItemSlot *a, DrawObjFull *who) {
    u32 flags = ItemSlot_TypeInfo(a)->flags;

    if (*(u8 *)0x491366 & 1) {
        return 2;
    }
    if (flags & 0x2000000) {
        if (Char_FindItemSlot(who, ITEM_LUCKY_COIN) != 0) {
            a->count -= 2;
        } else {
            a->count -= 4;
        }
        if (a->count <= 0) {
            a->count = 1;
        }
    }
    if (a->count < 2) {
        if (flags & 0x80000) {
            a->count = 0;
            func_00589360(a->index, who);
            return 3;
        }
    }
    if (flags & 0x1000000) {
        return 1;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: written as a switch so
       the two results stay separate branches (a plain if becomes a conditional move) */
    switch (flags & 0x100000) {
    case 0:
        return 2;
    }
    return 1;
}

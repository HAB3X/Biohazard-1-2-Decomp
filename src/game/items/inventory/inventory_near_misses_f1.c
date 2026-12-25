/* FILE 1 ONLY | game > items > inventory > inventory_near_misses_f1.c */
/* The junk parts combination (kinds 18 and 19).

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "gamedecl.h"
#include "game_items_inventory_decls.h"
#include "enums/item_id.h"

/* Combination kinds 18 and 19: the junk parts are used on another item, which turns into a new item; one of the junk
   parts is spent, and the last one goes.

   When it runs: when the player combines the junk parts with another item on the item screen (Item_Combine).
   In: it, the item used (it must be the junk parts); target, the item that changes; id, what it becomes (below 0: no
   change). Out: 0 nothing happened; 1 it changed; 2 it changed and the junk parts are used up.
   Name: worked out from what it does (combination kinds 18 and 19 use the junk parts).

   Games: File 1 only.
   Versions: Japanese. */
s32 Combine_UseJunkParts(ItemSlot *it, ItemSlot *target, s16 id) {
    s32 r = 0;

    if (it->itemId != ITEM_JUNK_PARTS) {
        return 0;
    }
    if (id >= 0) {
        ItemSlot_SetItem(target, id);
        it->count--;
        r = 1;
        if (it->count <= 0) {
            ItemSlot_UseUp(it->index);
            r = 2;
        }
    }
    return r;
}

#include "talkcond.h"

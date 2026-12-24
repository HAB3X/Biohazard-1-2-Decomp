/* FILE 2 ONLY | game > items > inventory > inventory_11_f2.c */
/* Small File 2 item helpers: swapping two counts, spending a placed item 0x2B01, and removing a placed item.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "actord.h"
#include "gamedecl.h"
#include "game_items_inventory_decls.h"
#include "partner_ai_file2.h"

void RoomItem_SendRemove(u8 i, u16 item, ItemSlot *slot);

/* A combination kind of File 2's: the two items swap counts, always.

   Out: always 1.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00587A50(ItemSlot *a, ItemSlot *b) {
    s16 count = b->count;

    b->count = a->count;
    a->count = count;
    return 1;
}

/* Spends one of a placed item 0x2B01 (not named yet); with none left, it is taken out of the game and the other
   players' machines are told (RoomItem_SendRemove).

   In: i, the item slot. Out: nothing. Any other item is left alone.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058A460(u16 i) {
    ItemSlot *slot = &gRoomItems[i];
    u16 item;

    if (slot->active != 0) {
        item = slot->itemId;
        if (item == 0x2B01) {
            slot->count--;
            if (slot->count <= 0) {
                RoomItem_SendRemove(i, item, slot);
            }
        }
    }
}

/* Takes a placed item out of the game (RoomItem_RemoveSingleUse) and tells the other players' machines (operation 4).

   In: i, the item slot; item and slot, not read. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void RoomItem_SendRemove(u8 i, u16 item, ItemSlot *slot) {
    if (gRoomItems[i].active != 0) {
        Item_SendOperation(i, 0, 4);
        RoomItem_RemoveSingleUse(i);
    }
}

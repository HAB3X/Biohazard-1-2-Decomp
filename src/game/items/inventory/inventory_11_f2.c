/* FILE 2 ONLY | game > items > inventory > inventory_11_f2.c */
/* Small File 2 item helpers: swapping two counts, spending a placed item 0x2B01, and removing a placed item.
   Item 0x2B01 is a scenario's own item (the item list gives numbers from 10000 up no name): put down (it starts as
   item 0x2B02), it is the item File 2's enemies go for and eat (Enemy_EatNearestItem).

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

/* Combination kinds 11 and 12 in File 2 (kind 12 is 11 with the two items the other way round): the two items swap
   counts, always (File 1's Combine_SwapCounts also checks the counts first). Which item pairs use these kinds comes
   from the scenario's item table, not the code.

   When it runs: when File 2's player combines two items (Item_Combine, ItemSlot_MovePairQuantity).
   Out: always 1.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00587A50(ItemSlot *a, ItemSlot *b) {
    s16 count = b->count;

    b->count = a->count;
    a->count = count;
    return 1;
}

/* Spends one of the placed item 0x2B01; with none left, it is taken out of the game and the other players' machines
   are told (RoomItem_SendRemove).

   When it runs: when an enemy eats the item nearest to it (Enemy_EatNearestItem, player_9_f2.c); the player sees the
   pile shrink and then vanish.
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

/* Takes a placed item out of the game (RoomItem_RemoveSingleUse) and tells the other players' machines (operation 4,
   "remove a single-use item"), so it vanishes on every screen.

   When it runs: when an enemy has eaten the last of item 0x2B01 (func_0058A460), and in Desperate Times when the
   placed item 0x2CF7's time runs out (func_00566DA0).
   In: i, the item slot; the other two values are passed but never read. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomItem_SendRemove(u8 i, u16 item, ItemSlot *slot) {
    if (gRoomItems[i].active != 0) {
        Item_SendOperation(i, 0, 4);
        RoomItem_RemoveSingleUse(i);
    }
}

/* FILE 2 ONLY | game > items > inventory > inventory_count_in_room_f2.c */
/* Counting how many of one item lie in a room.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

/* Counts how many of one item lie placed in one room (nobody carries them, and slot flag 1, "placed, in play", is on).

   When the game runs it: when the game checks whether another placed item fits in a room (Item_CanUseInRoom).
   In: room, the room; id, the item number. Out: how many there are.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 RoomItem_CountInRoom(u8 room, u16 id) {
    s8 n = 0;
    s32 i;
    ItemSlot *it = gRoomItems;

    for (i = 0; i < 256; i++, it++) {
        if (it->active != 0 && it->owner == 0 && (it->flags & 1) && (u8)it->room == room && it->itemId == id &&
            it->owner == 0) {
            n++;
        }
    }
    return n;
}

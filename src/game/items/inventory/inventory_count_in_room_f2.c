/* FILE 2 ONLY | game > items > inventory > inventory_count_in_room_f2.c */
/* Counts the items with a given id that lie in a given room (File 2). */
#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"

/* Counts the items with the given id that lie in the given room: in use, with flag 1 and carried by nobody.
   File 2 only. */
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

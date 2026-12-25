// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* FILE 2 ONLY | game > items > reserve_item_slot_for_player_f2.c */
/* Items, File 2: reserving an item for the player who is picking it up.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "item.h"
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "caterpillar_init_f1.h"

/* Reserves an item slot for a player who is picking the item up, unless the player has flag 0x2000000.

   How the games differ: File 1's is ItemSlot_Reserve.
   No C function calls it yet (its callers are still assembly).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void reserve_item_slot_for_player(u8 slot, u8 player) {
    ItemSlot *e = &gRoomItems[slot];

    if (e->active != 0 && !(gPlayers[player].flags & 0x02000000)) {
        e->reservedBy = player + 1;
    }
}

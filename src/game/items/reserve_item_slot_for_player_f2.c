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

/* Reserves an item slot for a player who is picking the item up, so no one else can take it meanwhile, unless the
   player's items have already been dropped (flag 0x2000000, which Char_DropHeldItems sets when the player goes down).

   How the games differ: File 1's is ItemSlot_Reserve.
   When it runs: when a player swaps items with another player (called only from File 2 code not yet turned into C,
   swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void reserve_item_slot_for_player(u8 slot, u8 player) {
    ItemSlot *e = &gRoomItems[slot];

    if (e->active != 0 && !(gPlayers[player].flags & 0x02000000)) {
        e->reservedBy = player + 1;
    }
}

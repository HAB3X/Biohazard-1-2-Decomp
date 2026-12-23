/* FILE 1 ONLY | game > items > item actions > item_actions_f1.c */
/* Giving, taking and swapping items between characters and the room. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "batch_gameplay_step.h"
#include "game_items_item_actions_f1_decls.h"
#include "enums/actor_type.h"

s8 remap_active_resource_content_zero_one_b(s8 slot);
extern u8 gPlayers[];
extern u16 gRoomItemId[];

/* Remaps a special item's content and puts it away if it is the item in hand. Mode 0 acts only for the player's own
   actor and mode 1 only for others; logs the change in the actor's item-action word.
   File 1 only. */
s32 remap_item_content(DrawObjFull *o, s32 mode, s8 slot) {
    s32 result;

    if (o->type != ACTOR_TYPE_NPC) {
        switch ((u8)mode) {
        case 0:
            if (o->kind != gGame.playerNo) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == gGame.playerNo) {
                return -1;
            }
            break;
        }
    }
    result = remap_active_resource_content_zero_one_b(slot);
    switch (result) {
    case 1:
        if (o->handItem == (u8)slot) {
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        break;
    }
    if ((u8)mode == 1) {
        return result;
    }
    o->itemEvents |= 0x8000;
    o->itemA = slot;
    return result;
}

/* Counts an acquisition for statistics: when the owner is not in the excluded states, the local machine reports the
   item taken from it and the item given to the actor.
   File 1 only. */
void report_item_transfer(DrawObjFull *o, s32 owner, s32 item) {
    s32 index;

    if (owner != 0) {
        index = (u8)owner;
        if (!(*(s32 *)(D_00476890 + index * 0x10E0) & 0x5E4)) {
            if (is_locally_controlled_actor(o) == 1) {
                gItemsGivenCount[0]++;
                Log_EventRecordWithValues(0xB, gRoomItemId[(u8)item * 30], D_00476888[index * 0x10E0]);
            }
            if (is_locally_controlled_actor((DrawObjFull *)(gPlayers + (index - 1) * 0x10E0)) == 1) {
                gItemsTakenCount[0]++;
                Log_EventRecordWithValues(0xA, gRoomItemId[(u8)item * 30], o->character);
            }
        }
    } else if (is_locally_controlled_actor(o) == 1) {
        Log_EventRecordWithValues(0x20, gRoomItemId[(u8)item * 30], 0);
    }
}

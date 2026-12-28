/* FILE 1 ONLY | game > items > item actions > item_actions_f1.c */
/* File 1's own item actions: a gun breaking in a character's hands, and counting items that change hands for the
   results screen.

   Games: File 1 only.
   Versions: Japanese. */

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

s8 ItemSlot_BreakGun(s8 slot);
extern u8 gPlayers[];
extern u16 gRoomItemId[];

/* Character o's gun in slot breaks (ItemSlot_BreakGun): if o held it, it is put away and the hand is empty.
   Runs from the struggle steps (Char_TransformHeldItem), and when another player's machine reports it.
   In: mode 0: run on o's own machine only; mode 1: on the others only (computer-run people, NPCs, skip the test).
   Out: ItemSlot_BreakGun's answer (1 broke, 0 not); -1 when this machine skips it. Except in mode 1, o sets the note
   0x8000 ("a gun broke") in its item news (o->itemEvents), which its next update message carries to the others.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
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
    result = ItemSlot_BreakGun(slot);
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

/* Counts an item that changed hands, for the player's file and the results screen: when character o took item from
   player owner (number + 1) who was not down (none of the status marks 0x5E4, the downed and similar states), o's
   machine counts one more given to it (gItemsGivenCount, file event 11, 0xB) and the owner's machine one more taken
   from it (gItemsTakenCount, file event 10, 0xA). An item from nobody is logged as picked up (file event 32, 0x20) on
   o's own machine.
   Runs after every pick-up, swap or combine that moves an item between characters.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void report_item_transfer(DrawObjFull *o, s32 owner, u8 item) {
    s32 index;

    if (owner != 0) {
        index = (u8)owner;
        if (!(*(s32 *)(D_00476890 + index * CHARACTER_SIZE) & 0x5E4)) {
            if (is_locally_controlled_actor(o) == 1) {
                gItemsGivenCount[0]++;
                Log_EventRecordWithValues(0xB, gRoomItemId[(u8)item * 30], D_00476888[index * CHARACTER_SIZE]);
            }
            if (is_locally_controlled_actor((DrawObjFull *)(gPlayers + (index - 1) * CHARACTER_SIZE)) == 1) {
                gItemsTakenCount[0]++;
                Log_EventRecordWithValues(0xA, gRoomItemId[(u8)item * 30], o->character);
            }
        }
    } else if (is_locally_controlled_actor(o) == 1) {
        Log_EventRecordWithValues(0x20, gRoomItemId[(u8)item * 30], 0);
    }
}

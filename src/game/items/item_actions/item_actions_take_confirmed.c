/* BOTH GAMES | game > items > item actions > item_actions_take_confirmed.c */
/* Picking up the item the player chose: into a free slot, or combined with or swapped for an item already carried.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "caterpillar_init_f1.h"
#include "engine_sound_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_items_inventory_decls.h"
#include "shared_decls.h"
#include "game_items_room_items_decls.h"
#include "game_scripts_decls.h"
#include "enums/character.h"
#include "enums/actor_type.h"

extern u8 D_0048C014[];     /* set by the pick-up menu (item_menu_control.c); what it counts is not settled */

s32 Char_GetItemRoom(DrawObjFull *o);
s32 Char_ExtraRoomForItem(DrawObjFull *o, s32 item);
s32 Item_PickUpFromRoom(DrawObjFull *o, u8 mode, s32 owner,
                                                                        s32 item);
void remove_resource_position_marker(DrawObjFull *o, s32 slot);
s16 Item_GetCombineKind(u8 a, u8 b);
s8 Item_CombineRoomAndHeld(DrawObjFull *o, u8 mode, s32 owner,
                                                                              u8 held, u8 item);
s8 Item_SwapRoomItemAndLog(DrawObjFull *o, u8 kind, u8 item, u8 held);
s8 swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate(DrawObjFull *o, u8 kind, u8 owner,
                                                                                 u8 item, u8 held);
void ItemPosition_Record(void *unused, u8 slot);
void Char_AddItem(DrawObjFull *o, u8 slot);
s8 get_resource_template_signed_byte(u8 item);

/* When our own character gets an item that sets a story flag (item flag 0x10), sets that flag. A macro: the original
   looks the item up again for each use. */
#define FLAG_ITEM_OBTAINED(o, item)                                                 \
    if (is_locally_controlled_actor(o) == 1 && ItemSlot_TestFlags(item, 0x10)) {    \
        s8 flag = get_resource_template_signed_byte(item);                          \
        if (flag != -1) {                                                           \
            FlagBank_Set(flag);                                       \
        }                                                                           \
    }

/* Character o takes the room item it chose to pick up (o->pickUpItem), after the player confirmed.

   What the player sees: with held 0, the item goes into a free slot (a large item needs two); with held set, the item
   is combined with the carried item held (combination kind 3, two stacks of one item join) or swapped for it, and the
   old item is left on the floor. Each way has its own sound.
   When the game runs it: when the pick-up step ends with the player's yes.
   In: held, the carried item chosen for the swap (0: none). Out: 0 when there is no room (or o is an NPC), 1 otherwise
   (also when the pick-up failed).

   Pieces: no held item: check room (the four slots, or for Yoko and Cindy the extra places when the cursor is past the
   four), pick up, then give. A held item: try to combine first (for a stack merge, or when the pick-up menu's two
   bytes say so: D_0048C014[0] 2 or more and D_0048C015[0] 1, the second being the player's left-or-right answer on
   that menu); else check room and swap with a lying item, or with one another player has. Then give the item and set
   its story flag.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 Item_TakeConfirmed(DrawObjFull *o, u8 held) {
    ItemSlot *slot = &gRoomItems[o->pickUpItem];
    u32 needed;
    u32 freed;
    u32 room;

    o->useItem = held;
    o->unkC80[0] = slot->index;
    if (o->type == ACTOR_TYPE_NPC) {
        return 0;
    }
    /* No carried item chosen: check room, pick it up, then give it. */
    if (held == 0) {
        if (gItemCursor[0] < 4 || o->character < CHARACTER_YOKO) {
            needed = ItemSlot_TestFlags(slot->index, 0x20000) ? 2 : 1;
            if (Char_GetItemRoom(o) < needed) {
                return 0;
            }
        } else if (!Char_ExtraRoomForItem(o, slot->index)) {
            return 0;
        }
        if ((s8)Item_PickUpFromRoom(o, 0, (u8)slot->owner,
                                                                                    slot->index) == 0) {
            return 1;
        }
        if (is_locally_controlled_actor(o) == 1) {
            play_bank_sound_default(7, 0);
        }
        remove_resource_position_marker(o, slot->index);
        goto give;
    }
    /* A carried item chosen: combine first when the pair merges stacks (kind 3), or when the pick-up menu's bytes
       say so (see above). Each case runs on into the next: 2 also takes the map marker off, 1 and 2 play the sound. */
    if ((D_0048C014[0] >= 2 && D_0048C015[0] == 1) || Item_GetCombineKind(held, slot->index) == 3) {
        switch (Item_CombineRoomAndHeld(o, 0, (u8)slot->owner, held,
                                                                                            slot->index)) {
        case 2:
            remove_resource_position_marker(o, slot->index);
        case 1:
            if (is_locally_controlled_actor(o) == 1) {
                play_bank_sound_default(5, 0);
            }
        case 0:
            return 1;
        }
    }
    /* Swap: the slots the old item frees must make room for the new one. */
    needed = ItemSlot_TestFlags(slot->index, 0x20000) ? 2 : 1;
    freed = ItemSlot_TestFlags(held, 0x20000) ? 2 : 1;
    room = Char_GetItemRoom(o);
    if (room + freed < needed) {
        return 0;
    }
    /* A lying item: swap, and mark where the old one now lies. One another player has: swap with them. */
    if (slot->owner == 0) {
        if (Item_SwapRoomItemAndLog(o, 0, slot->index, held) == 0) {
            return 1;
        }
        remove_resource_position_marker(o, slot->index);
        ItemPosition_Record(o, held);
        if (is_locally_controlled_actor(o) == 1) {
            play_bank_sound_default(8, 0);
        }
    } else {
        if (swap_owned_resource_contents_with_peer_claims_and_authority_reporting_candidate(o, 0, slot->owner,
                                                                                          slot->index, held) != 1) {
            return 1;
        }
        if (is_locally_controlled_actor(o) == 1) {
            play_bank_sound_default(8, 0);
        }
        goto swapped;
    }
give:
    /* Into the extra places when the cursor is past the four (Yoko and Cindy), else the four slots. */
    if (gItemCursor[0] >= 4 && o->character >= CHARACTER_YOKO) {
        Char_AddExtraItem(o, slot->index);
    } else {
        Char_AddItem(o, slot->index);
    }
    FLAG_ITEM_OBTAINED(o, slot->index);
    return 1;
swapped:
    FLAG_ITEM_OBTAINED(o, held);
    return 1;
}

/* Not finished: this C plays the same but does not rebuild the original byte for byte yet, so the build uses the
   original's machine code. 8 of its machine words differ: the original turns the combine answer into a signed number
   once for the choice and again in each case, and this compiler copies that only with an odd double conversion. */
#ifdef NON_MATCHING

void Char_TidyItems(DrawObjFull *o);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot);
void report_item_transfer(DrawObjFull *o, s32 owner, s32 item);
void show_local_player_obtained_item_text(s32 item, u8 slot);

/* Takes the item away from the player who had it (owner: their number + 1): out of a downed player's left-behind list,
   or out of their slots.
   Used by Item_CombineRoomAndHeld.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
static inline void take_from_owner(DrawObjFull *o, s32 owner, u8 item) {
    DrawObjFull *other;

    if (gPlayers[(u8)owner - 1].status & 0x5E4) {
        Item_RemoveFromBankList((u8)owner - 1, item);
        Item_RegroupBankList((u8)owner - 1);
    } else {
        o->motionKind = 0x3E; /* what others see it doing: motion 62 (0x3E), not named yet */
        other = &gPlayers[(u8)owner - 1];
        Char_LetGoOfItem(other, item);
        Char_TidyItems(other);
    }
}

/* Combines the room item item with the carried item held (owner: the player who had the room item, number + 1).
   In: mode 0: run on o's own machine only; mode 1: on the others only. Out: 0 when they do not combine; 1 the stacks
   merged and the room item is left: o picks it up when it has room; 2 the room item was used up into held; -1 when o
   is not a player or this machine skips it. Except in mode 1, o sets the note 0x100 ("combined a picked-up item with
   a carried one") in its item news (o->itemEvents), which its next update message carries to the others.
   Runs when a pick-up merges with a carried item (Item_TakeConfirmed), and on the others' machines.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s8 Item_CombineRoomAndHeld(DrawObjFull *o, u8 mode, s32 owner,
                                                                              u8 held, u8 item) {
    s8 result = 0;
    s32 kind;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (o->kind != gGamePlayerNo[0]) {
            return -1;
        }
        break;
    case 1:
        if (o->kind == gGamePlayerNo[0]) {
            return -1;
        }
        break;
    }
    kind = ItemSlot_CombinePair(held, item);
    switch ((s8)(u8)kind) {
    case 0:
        return 0;
    case 1:
        result = (s8)kind;
        o->motionKind = 0x3E; /* what others see it doing: motion 62 (0x3E), not named yet */
        if (Char_GetItemRoom(o) == 0) {
            if (owner != 0) {
                ItemSlot_RemoveActor(item);
            }
        } else if (ItemSlot_PickUp(item, o->kind) == 1) {
            Char_AddItem(o, item);
            Char_TidyItems(o);
            if (owner != 0) {
                take_from_owner(o, owner, item);
            }
            report_item_transfer(o, owner, item);
        }
        break;
    case 2:
        result = (s8)kind;
        if (owner != 0) {
            take_from_owner(o, owner, item);
        }
        show_local_player_obtained_item_text(gRoomItems[held].itemId, o->kind);
        report_item_transfer(o, owner, held);
        break;
    }
    if (mode == 1) {
        return result;
    }
    o->itemEvents |= 0x100;
    o->itemA = held;
    o->itemB = item;
    o->itemHolder = owner;
    return result;
}
#endif

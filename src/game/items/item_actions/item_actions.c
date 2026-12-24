/* BOTH GAMES | game > items > item actions > item_actions.c */
/* Giving, taking and swapping items between characters and the room. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "talkcond.h"
#include "effect.h"
#include "enemy.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "engine_text_decls.h"
#include "game_items_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_items_room_items_decls.h"
#include "enums/character.h"
#include "enums/actor_type.h"
#include "item_actions_decls.h"
#include "ctrl_bits.h"

extern char D_0070E550[];
extern u8 gRoomItemId[];
extern u8 D_006D8AB0[][8];
extern u8 (*D_006D8B30[])(DrawObjFull *o, u8 *p);

void Char_SendUpdate(DrawObjFull *o, u8 kind);
ItemInfo *ItemSlot_GetInfo(u8 i);
s32 ItemSlot_GetClass(s32 i);       /* items.c takes a u8; the caller here passes the slot as it is */
void remove_first_position_record_id(u8 slot);

extern u32 gCtrlRepeat[][12]; /* the pads: the first word holds the direction bits */
extern u8 D_00389749[];      /* whether the action after each one exists */

#define PadDir(p) ((gCtrlRepeat[(u8)(p)][0] | ((gCtrlRepeat[(u8)(p)][0] & 0xF0000) >> 16)) & 0xF)
u8 *get_item_cell_text(void *s);
void set_item_message(void *src, s32 v);
s32 Char_ItemActionBlocked(DrawObjFull *o, u8 what);
s32 handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate(DrawObjFull *o, s32 a);
s32 Char_LetGoOfItem(DrawObjFull *o, u8 item);
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
s32 Item_SwapHeldWithRoomItem(u8 item, u8 held);
void store_position_record(ItemPosition *rec);
void ItemSlot_RemoveActor(s32 i);
s8 Item_RemoveFromBankList(s8 index, s8 id);
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot);

/* Copies the message that tells why an item cannot be used into a shared buffer (a different one for item 0x3201)
   and returns it.
   File 1 only. */
char *Item_CopyRejectionText(u8 slot) {
    strcpy(D_0070E550, get_item_use_rejection_text_unchecked(0));
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: a one-case switch gives
       the original's beq-over-jump layout; an if gives a short branch. */
    switch (*(u16 *)(gRoomItemId + slot * 60)) {
    case 0x3201:
        strcpy(D_0070E550, get_item_use_rejection_text_unchecked(1));
        break;
    }
    return D_0070E550;
}

/* The weapon kind of item slot i (ItemSlot_GetWeapon's answer as a signed byte).
   Both games. */
s16 Item_GetWeaponKind(u8 i) {
    return ItemSlot_GetWeapon(i);
}

/* The weapon kind of the item in o's hand (0 none).
   Both games. */
s16 Char_GetHeldWeaponKind(DrawObjFull *o) {
    s16 r = 0;

    if (o->handItem != 0) {
        r = ItemSlot_GetWeapon(o->handItem);
    }
    return r;
}

/* Takes item slot out of o's slots (Char_GetItemPlace: its place, bit 0x80 the extra ones); 1 if it
   wasn't there.
   Both games. */
s32 Char_TakeOutItem(DrawObjFull *o, u8 slot) {
    u8 k = Char_GetItemPlace(o, slot);

    if (k == 0xFF) {
        return 1;
    }
    if (k & 0x80) {
        o->extraItems[k & 0x7F] = 0;
    } else {
        o->items[k] = 0;
    }
    return 0;
}

/* o lets go of item slot (out of its hand too); 1 if it didn't have it.
   Both games. */
s32 Char_LetGoOfItem(DrawObjFull *o, u8 slot) {
    if (Char_TakeOutItem(o, slot) != 0) {
        return 1;
    }
    if (o->otherHandItem == slot) {
        ItemSlot_PutAway(slot);
        o->otherHandItem = 0;
        o->weaponKind = 0;
    }
    if (o->handItem == slot) {
        ItemSlot_PutAway(slot);
        o->handItem = 0;
        o->weaponKind = 0;
    }
    return 0;
}

/* The slot holding item id: the character's four (0xC84), then the 0x20 extra ones (0xC88).
   Both games. */
u8 Char_FindItemSlot(DrawObjFull *o, u16 id) {
    u32 i;
    u8 k;

    for (i = 0; i < 4; i++) {
        k = o->items[i];
        if (k != 0
#ifdef VERSION_F2
            && gRoomItems[k].active != 0
#endif
            && id == gRoomItems[k].itemId) {
            return k;
        }
    }
    for (i = 0; i < 32; i++) {
        k = o->extraItems[i];
        if (k != 0
#ifdef VERSION_F2
            && gRoomItems[k].active != 0
#endif
            && id == gRoomItems[k].itemId) {
            return k;
        }
    }
    return 0;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Where o keeps item slot: 0-3 its four, 0x80 + n the extra ones; 0xFF nowhere.
   File 1 only. */
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot) {
    u32 i;

    for (i = 0; i < 4; i++) {
        if (o->items[i] == slot) {
            return i;
        }
    }
    for (i = 0; i < 32; i++) {
        if (o->extraItems[i] == slot) {
            return i | 0x80;
        }
    }
    return 0xFF;
}

/* Room left in the character's four slots (an item with flag 0x20000 takes two).
   Both games. */
s32 Char_GetItemRoom(DrawObjFull *o) {
    u32 i = 0;
    s32 n = 0;

    do {
        if (o->items[i] != 0) {
            n += ItemSlot_TestFlags(o->items[i], 0x20000) != 0 ? 2U : 1U;
        }
        i++;
    } while (i < 4);
    return 4 - n;
}

/* Room for item (slot) in character 6's extra four, or character 7's three for each of the
   items 0x12C-0x12E.
   Both games. */
s32 Char_ExtraRoomForItem(DrawObjFull *o, s32 item) {
    u8 c = o->character;
    s32 n = 0;
    u32 i;
    u16 id;

    if (c == CHARACTER_YOKO) {
        for (i = 0; i < 4; i++) {
            if (o->extraItems[1 + i] == 0) {
                n++;
            }
        }
    }
    if (gRoomItems[item].active == 0) {
        return n;
    }
    id = gRoomItems[item].itemId;
    if (c == CHARACTER_CINDY && id >= 0x12C && id < 0x12F) {
        switch (id) {
        case 0x12C:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[1 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12D:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[10 + i] == 0) {
                    n++;
                }
            }
            break;
        case 0x12E:
            for (i = 0; i < 3; i++) {
                if (o->extraItems[0x13 + i] == 0) {
                    n++;
                }
            }
            break;
        }
    }
    return n;
}

/* Copies the 8 bytes that o's current item slot's kind (its info's unk10) has in D_006D8AB0 to
   D_00389748; 0 when the item has none.
   Both games. */
s32 ItemMenu_LoadActions(DrawObjFull *o) {
    s8 k = FIELD(ItemSlot_GetInfo(o->items[gItemCursor[0]]), s8, 0x10);
    u32 i;

    if (k == -1) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        gItemCursor[8 + i] = D_006D8AB0[k][i];
    }
    return 1;
}

/* Runs o's current effect (unkC84's entry gItemCursor[0]) through its handler in D_006D8B30 and
   tells the others when o's unkD92 got set; 1 when there is no effect.
   Both games. */
u8 ItemMenu_RunSelected(DrawObjFull *o) {
    u8 r;

    if (o->items[gItemCursor[0]] == 0) {
        return 1;
    }
    r = D_006D8B30[gItemCursor[8 + gItemCursor[1]]](o, &o->items[gItemCursor[0]]);
    if (o->itemEvents != 0) {
        Char_SendUpdate(o, 7); /* (online) tell the other players' machines (update kind 7) */
        o->itemEvents = 0;
    }
    return r;
}

/* Returns 1.
   File 1 only. */
s32 func_005C2370(void) {
    return 1;
}

/* Shows the text of the item in slot p[0] for 120 frames; 1.
   Both games. */
s32 ItemAction_ShowText(void *unused, u8 *p) {
    D_0023BE94 = (s32)get_item_cell_text(&gRoomItems[p[0]]);
    D_0023BE90 = 0x78;
    set_item_message((void *)D_0023BE94, 0x78);
    return 1;
}

#ifdef VERSION_F1
/* Uses *item at a spot with the server's say: puts the item in hand away, starts action 1 sub-action 0x24 and sends
   the use; then waits for button 0x10 (online, the answer to the request comes within 1200 frames: yes takes the
   item's object away) and ends with sub-action 0x25. Returns 1 when the sequence is over or was stopped.
   File 1 here.
   File 1 only. */
s32 Item_UseAtSpotWithServer(DrawObjFull *o, u8 *item) {
    u8 h;

    if (Char_ItemActionBlocked(o, 6)) {
        return 1;
    }
    switch (D_00389745[0]) {
    case 0:
        D_00389745[0] = 2;
        if ((h = o->handItem) != 0 && h == *item) {
            o->itemEvents |= 0x40;
            o->useItem = o->handItem;
            ItemSlot_PutAway(o->handItem);
            o->handItem = 0;
            o->weaponKind = 0;
        }
        break;
    case 1:
        if (o->motionKind != 0x17) {
            D_00389745[0]++;
        }
        break;
    case 2:
        D_00389745[0]++;
        o->useItem = *item;
        o->act[0] = 1;
        o->act[1] = 0x24;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart((ActorD *)o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        clear_answer_and_send_item_message(o, 2, *item);
        if (is_session_offline() == 1) {
            ItemSlot_Release(*item, 0xFF);
        }
        break;
    case 3:
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (o->ctrl.pressed & CTRL_RUN) {
            clear_answer_and_send_item_message(o, 1, o->useItem);
            D_00389745[0]++;
            o->timer3 = 0x4B0;
        }
        if (!is_session_submode_1_or_2()) {
            D_00389745[0] = 5;
        }
        turn_actor_yaw_to_stick_heading(o);
        break;
    case 4:
        if (o->act[1] != 0x24) {
            return 1;
        }
        if (is_session_submode_1_or_2() == 1) {
            if (o->serverAnswer != 0 && o->serverAnswerTo != o->requestId) {
                o->serverAnswer = 0;
            }
            switch (o->serverAnswer) {
            case 1:
                Item_RemoveFromRoomForActor(o, 0, o->useItem);
                D_00389745[0]++;
                break;
            case 2:
                D_00389745[0] = 3;
                break;
            default:
                if (o->timer3 != 0) {
                    o->timer3--;
                }
                if (o->timer3 == 0) {
                    D_00389745[0] = 3;
                }
                break;
            }
            o->serverAnswer = 0;
        }
        break;
    case 5:
        if (o->act[1] != 0x24) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x25;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart((ActorD *)o); /* remember where it stands as this begins */
        Char_SendUpdate(o, 1); /* (online) send its new step to the other players' machines */
        return 1;
    }
    return 0;
}
#endif

/* Returns 1 when the actor's flags block mode 7; otherwise lets the selected item's use command run.
   File 1 only. */
s32 ItemMenu_UseSelected(DrawObjFull *o, s32 a) {
    if (Char_ItemActionBlocked(o, 7)) {
        return 1;
    }
    return handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate(o, a);
}

/* Does nothing.
   Both games. */
void func_005C3950(void) {
}

/* Moves one of the item screen's cursors one step by the pad direction (1 less, 2 more): mode 0 the
   item (0 to 3), mode 1 the action (stopping at the last action that exists), mode 4 a two-way
   choice, mode 6 the target (0 to 3). Plays the cursor sound when the cursor moved.
   Both games. */
void ItemMenu_MoveCursor(DrawObjFull *o, s32 mode) {
    s32 old;
    s32 v;
    s32 sel = (is_session_submode_1_or_2() == 1) ? 0 : o->kind;
    u32 pad = sel & 0xFF;

    switch (mode & 0xFF) {
    case 0:
        switch (PadDir(pad)) {
        case 1:
            if (gItemCursor[0] > 0) {
                gItemCursor[0]--;
                request_bank_zero_sound_event_two();
            }
            break;
        case 2:
            if (gItemCursor[0] < 3) {
                gItemCursor[0]++;
                request_bank_zero_sound_event_two();
            }
            break;
        }
        break;
    case 1:
        old = gItemCursor[1];
        switch (PadDir(pad)) {
        case 1:
            gItemCursor[1] = old - (old > 0);
            break;
        case 2:
            gItemCursor[1] += (old >= 7) ? 0 : (D_00389749[old] != 0);
            break;
        }
        if (old != gItemCursor[1]) {
            request_bank_zero_sound_event_two();
        }
        break;
    case 4:
        v = gItemCursor[2];
        switch (PadDir(pad)) {
        case 1:
            gItemCursor[2] = v - (v > 0);
            break;
        case 2:
            gItemCursor[2] = v + (v < 1);
            break;
        }
        if (v != gItemCursor[2]) {
            request_bank_zero_sound_event_two();
        }
        break;
    case 6:
        switch (PadDir(pad)) {
        case 1:
            if (gItemCursor[2] > 0) {
                gItemCursor[2]--;
                request_bank_zero_sound_event_two();
            }
            break;
        case 2:
            if (gItemCursor[2] < 3) {
                gItemCursor[2]++;
                request_bank_zero_sound_event_two();
            }
            break;
        }
        break;
    case 2:
    case 3:
    case 5:
    case 7:
    case 8:
        break;
    }
}

/* Swaps the room item `item` for the carried item `held` of player o and tells the others: kind 0 runs only on o's own
   machine, kind 1 only on the other machines. Returns the swap's result, or -1 when this machine skips it.
   Both games. */
s8 Item_SwapRoomItemAndLog(DrawObjFull *o, u8 kind, u8 item, u8 held) {
    s8 result;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
    switch (kind) {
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
    if (o->handItem == held) {
        o->handItem = 0;
        o->weaponKind = 0;
    }
    ItemSlot_PutAway(held);
    result = Item_SwapHeldWithRoomItem(item, held);
    switch (result) {
    case 1:
        Char_LetGoOfItem(o, held);
        if (is_session_up()) {
            ItemSlot_Release(held, o->kind);
        }
        show_local_player_obtained_item_text(gRoomItems[item].itemId, o->kind);
        if (is_locally_controlled_actor(o) == 1) {
            Log_EventRecordWithValues(0x20, gRoomItems[item].itemId, 0);
        }
        break;
    case 0:
    case 2:
        clear_answer_and_send_item_message(o, 2, item);
        return 0;
    }
    if (kind == 1) {
        return result;
    }
    o->itemEvents |= 2;
    o->itemA = item;
    o->itemB = held;
    return result;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Removes the room object of an item slot on behalf of an actor: mode 0 only when the actor is the local player,
   mode 1 only when it is not (any other mode always); then, unless the mode is 1, notes the slot and the 0x800 flag
   in the actor's item action. Returns 1, or -1 when the mode refused.
   File 1 only. */
s32 Item_RemoveFromRoomForActor(DrawObjFull *o, u8 mode, s32 slot) {
    if (o->type != ACTOR_TYPE_NPC) {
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
    }
    ItemSlot_RemoveActor(slot);
    if (mode == 1) {
        return 1;
    }
    o->itemEvents |= 0x800;
    o->itemA = slot;
    return 1;
}

/* NOT USED BY FILE 2: its own is in game/items/item_actions/item_actions_f2.c. */
/* Removes an id from the auxiliary list of a group (from 1) and regroups that list. Mode 0 acts only for our own player
   and mode 1 only for the others; notes the change in the player's item word, except in mode 1.
   File 1 only. */
s32 remove_bank_item(DrawObjFull *o, s32 mode, s8 group, s8 id) {
    s32 result;
    s32 index;

    if (o->type != ACTOR_TYPE_PLAYER) {
        return -1;
    }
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
    index = (s8)group - 1;
    result = Item_RemoveFromBankList(index, id);
    Item_RegroupBankList(index);
    if ((u8)mode == 1) {
        return result;
    }
    o->itemEvents |= 0x4000;
    o->itemA = id;
    o->itemB = group;
    return result;
}

/* Publishes the position of an item that nobody holds (class not 0, no owner) so the map can show it.
   Both games. */
void ItemPosition_Record(void *unused, s32 slot) {
    ItemPosition rec;
    s32 kind = (s8)ItemSlot_GetClass(slot);

    if (kind != 0) {
        if (gRoomItems[(u8)slot].owner == 0) {
            rec.slot = slot;
            rec.kind = (s8)kind - 1;
            rec.room = (u8)gRoomItems[(u8)slot].room;
            rec.x = gRoomItems[(u8)slot].pos[0];
            rec.z = gRoomItems[(u8)slot].pos[2];
            store_position_record(&rec);
        }
    }
}

/* remove_first_position_record_id for item slot when it has no owner or o is its owner (a player's number + 1,
   an NPC's model + 5).
   Both games. */
void remove_resource_position_marker(DrawObjFull *o, s32 slot) {
    s32 owner;

    ItemSlot_GetClass(slot);
    owner = (u16)gRoomItems[(u8)slot].owner;
    if (owner != 0) {
        if ((u16)owner != (o->type == ACTOR_TYPE_PLAYER ? o->kind + 1 : o->npcModel + 5)) {
            return;
        }
    }
    remove_first_position_record_id(slot);
}

/* Whether value is one of the eight entries in a row of the table D_006D8AB0.
   Both games. */
u8 ItemMenu_RowHasValue(u8 row, u8 value) {
    u8 found = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (value == D_006D8AB0[row][i]) {
            found = 1;
        }
    }
    return found;
}

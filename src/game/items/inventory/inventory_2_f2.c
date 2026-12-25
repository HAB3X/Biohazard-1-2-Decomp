/* FILE 2 ONLY | game > items > inventory > inventory_2_f2.c */
/* File 2's own item checks and small item actions: whether an item can be used or placed, changing an item, placing
   it above its holder, a script taking an item, and setting off a placed time bomb.

   Words used below: items numbered from 10000 up are scenarios' own items (the item list gives them no name). Item
   0x2B02 is put down as 0x2B01, which enemies go for and eat; item 0x2CF4 is put down as 0x2CF7, which Desperate
   Times counts down (room_items_6_f2.c); item 0xA1 is the time bomb once put down. Row flags are yes/no marks in an
   item kind's row of facts: 1 a weapon, 4 healing, 8 used in the room, 0x10 sets a story flag when taken, 0x40 a kind
   not named yet. An "operation" is one of the online item messages Item_RunRemoteOperation lists.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "npc.h"
#include "actor_f2.h"
#include "effect.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "model.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "message.h"
#include "caterpillar_init_f1.h"
#include "game_items_room_items_decls.h"
#include "enums/item_id.h"

Npc *Npc_FindByModel(s32 n);

s8 RoomItem_CountInRoom(u8 room, u16 id);
s32 ItemSlot_ChangeItem(u8 slot, s32 id);

u8 Char_FindItemSlot(DrawObjFull *o, u16 id);
void Item_SendOperation(u16 a, u8 b, u8 c);
void ItemSlot_UseUpAndCloseGapF2(DrawObjFull *o, u16 slot);
void TimeBomb_GoOff(u8 slot);

/* Says a healing item can be used: always 1 (Item_CanUse asks it for items whose row has flag 4).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005870D0(void) {
    return 1;
}

/* Says a weapon can be used: always 1 (Item_CanUse asks it for items whose row has flag 1).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005870E0(void) {
    return 1;
}

/* Says whether a character can put down one of the placed items (Item_CanUse's test for row flag 8).

   What the player sees: an item that cannot be put down now is refused.
   When it runs: every frame a computer-run character holds such an item ready (Item_CanUse, from update_held_item).
   In: item, the item slot; who, the character. Out: 1 yes, 0 no.
   The time bomb (0xA0) not while ten placed bombs (0xA1) lie in the room; item 0x2B02 not while ten 0x2B01 do; item
   0x2CF4 not while one 0x2CF7 does; and none of the three while the character has status mark 0x1000000 (a state not
   named yet). Any other item always can.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 Item_CanUseInRoom(ItemSlot *item, DrawObjFull *who) {
    switch (item->itemId) {
    case 0x2CF4:
        if ((s8)RoomItem_CountInRoom((u8)who->room, 0x2CF7) > 0) {
            return 0;
        }
        break;
    case 0x2B02:
        if ((s8)RoomItem_CountInRoom((u8)who->room, 0x2B01) >= 10) {
            return 0;
        }
        break;
    case ITEM_TIME_BOMB:
        if ((s8)RoomItem_CountInRoom((u8)who->room, 0xA1) >= 10) {
            return 0;
        }
        break;
    default:
        return 1;
    }
    return !(who->status & 0x1000000);
}

/* Says an item whose row has flag 0x40 (a kind not named yet) can be used: always 1 (Item_CanUse asks it last).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005871D0(void) {
    return 1;
}

/* Turns a carried item into another item (ItemSlot_ChangeItem); item 0x72 (the firebomb) gets a count of 5.

   When it runs: when File 2's player combines two items (Item_Combine).
   In: it, the item slot; the second value is passed but never read; id, the new item (below 0: no change). Out: 1
   when it changed, 0 when not.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 ItemSlot_ConvertTo(ItemSlot *it, s32 unused, s32 id) {
    s16 v = id;
    s32 r = 0;

    if (v >= 0) {
        ItemSlot_ChangeItem(it->index, id);
        if (v == 0x72) {
            it->count = 5;
        }
        r = 1;
    }
    return r;
}

/* Puts a carried item where its holder stands, 90 game units up (about chest height), sets its look number (byte
   0x2C, the number item looks are picked by) to 9, and makes its pick-up area (File 2's copy of File 1's
   ItemSlot_PlaceAboveHolder in inventory.c).

   When it runs: from a character's item-use task (tick_item_action_nine_task), at its start.
   In: slot, the item slot. Out: nothing.
   The holder is a player (owner 1-4) or a computer-run character (from 5).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RoomItem_PlaceOnOwner(u8 slot) {
    ItemSlot *rec = &gRoomItems[slot];
    DrawObjFull *owner;

    if (rec->active != 0 && rec->owner != 0) {
        if (rec->owner < 5) {
            owner = &gPlayers[rec->owner - 1];
        } else {
            owner = (DrawObjFull *)Npc_FindByModel(rec->owner - 5);
        }
        if (owner != NULL) {
            *(Vec3 *)rec->pos = *(Vec3 *)owner->pos;
            rec->pos[1] += 90.0f;
        }
        rec->unk2C = 9;
        ItemSlot_MakeArea(rec);
    }
}

/* Takes the first copy of an item out of a character's items, when a script takes it (File 2's copy of File 1's
   Char_ConsumeItemById). The other players' machines are told (operation 2, "take it out and close the gap") and the
   gap is closed up.

   When it runs: when a room script or a job takes an item from a player (Script_RemoveItemFromPlayer,
   ItemJob_TakeItemAndSetFlag, Job_OfferItem135Use); the player sees the item leave the list.
   In: o, the character; item, the item number. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Char_ConsumeItemById(DrawObjFull *o, u16 item) {
    u8 slot;

    if (o != NULL) {
        slot = Char_FindItemSlot(o, item);
        if (slot != 0) {
            Item_SendOperation(slot, o->kind, 2);
            ItemSlot_UseUpAndCloseGapF2(o, slot);
        }
    }
}

/* Gives the story flag an item sets when taken: an item whose row has flag 0x10 keeps the flag's number in its row
   (the byte item.h calls unkA); item 0x2D1E always gives flag 18 (0x12). -1 for an empty slot, a slot with no kind
   (0xFF) or an item without flag 0x10 (File 2's copy of File 1's get_resource_template_signed_byte).
   When it runs: when this machine's own character takes such an item (Item_TakeConfirmed, and Char_ReceiveUpdate
   when another machine reports the pick-up); the caller then sets that story flag (FlagBank_Set).
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
s8 get_resource_template_signed_byte(u8 i) {
    ItemSlot *e = &gRoomItems[i];
    s8 r;

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    if (ItemSlot_TestFlags(i, 0x10) == 0) {
        return -1;
    }
    r = (s8)gItemInfo[e->type].unkA[0];
    if (e->itemId == 0x2D1E) {
        r = 0x12;
    }
    return r;
}

/* Sets off a placed time bomb (item 0xA1) now: tells the other players' machines (operation 6, "the time bomb goes
   off") and makes it go off (TimeBomb_GoOff); the player sees the bang and the flash.

   When it runs: from File 2's routine for placed items (Items_RunTimers), before the bomb's time
   is up.
   In: slot, the item slot. Out: nothing. Any other item is left alone.
   Name: worked out from what it does (sets a placed time bomb off at once).

   Games: File 2 only.
   Versions: Japanese. */
void TimeBomb_SetOffNow(u32 slot) {
    if (gRoomItems[(u8)slot].active != 0 && gRoomItems[(u8)slot].itemId == 0xA1) {
        Item_SendOperation((u8)slot, 0, 6);
        TimeBomb_GoOff(slot);
    }
}

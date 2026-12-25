/* FILE 2 ONLY | game > items > inventory > inventory_2_f2.c */
/* File 2's own item checks and small item actions: whether an item can be used or placed, changing an item, placing
   it above its holder, a script taking an item, and setting off a placed time bomb.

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

/* Says a healing item can be used: always 1 (Item_CanUse's test for flag 4).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005870D0(void) {
    return 1;
}

/* Says a weapon can be used: always 1 (Item_CanUse's test for flag 1).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005870E0(void) {
    return 1;
}

/* Says whether a character can place one of the placed items (Item_CanUse's test for flag 8).

   What the player sees: an item that cannot be placed now is refused.
   In: item, the item slot; who, the character. Out: 1 yes, 0 no.
   The time bomb (0xA0) not while ten placed bombs (0xA1) lie in the room; item 0x2B02 not while ten 0x2B01 do; item
   0x2CF4 not while one 0x2CF7 does; and none of the three while the character's status has bit 0x1000000. Any other
   item always can.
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

/* Says an item with flag 0x40 can be used: always 1 (Item_CanUse's last test).

   Games: File 2 only.
   Versions: Japanese. */
s32 func_005871D0(void) {
    return 1;
}

/* Turns a carried item into another item (ItemSlot_ChangeItem); item 0x72 (the firebomb) gets a count of 5.

   When it runs: when File 2's player combines two items (Item_Combine).
   In: it, the item slot; unused, not read; id, the new item (below 0: no change). Out: 1 when it changed, 0 when not.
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

/* Puts a carried item where its holder stands, 90 units up, marks it with 9 (byte 0x2C) and makes its pick-up area
   (File 2's copy of File 1's ItemSlot_PlaceAboveHolder in inventory.c).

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
   Char_ConsumeItemById). The other players' machines are told (operation 2) and the gap is closed up.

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

/* Gives byte 0xA of the item's row (for an item with flag 0x10; item 0x2D1E always gives 0x12); -1 for an empty
   slot or an item without the flag (File 2's copy of File 1's get_resource_template_signed_byte). What the byte stands
   for is not known yet.
   When it runs: when another machine's update of a character arrives (Char_ReceiveUpdate).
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

/* Sets off a placed time bomb (item 0xA1) now: tells the other players' machines (operation 6) and makes it go off
   (TimeBomb_GoOff).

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

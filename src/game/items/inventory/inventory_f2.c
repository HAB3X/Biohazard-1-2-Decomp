/* FILE 2 ONLY | game > items > inventory > inventory_f2.c */
/* File 2's own item functions: moving counts, using an item once, taking one away, the item screen's turn angles, and
   the placed items (the time bomb and two others): putting them down, the bomb going off, its end.

   Words used below: items numbered from 10000 up (0x2971, 0x2B01, 0x2B02, 0x2CF4, 0x2CF7) are scenarios' own items;
   the game's item list gives them no name. Item 0xA1 is the time bomb once put down (the item list has no label for
   it either). Row flags are yes/no marks in an item kind's row of facts: 0x40000 used up when empty, 0x80000 turns
   into its next item when used. An "operation" is one of the online item messages Item_RunRemoteOperation lists.
   Counts written "A or B at half rate" follow the brief's frame rule: normal play runs at 30 frames a second
   (gOptions.halfRate on) and uses the smaller number; the larger is the same time at 60 a second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "partner_ai.h"
#include "game_game_flow_decls.h"
#include "game_items_inventory_decls.h"
#include "game_items_inventory_types.h"
#include "shared_decls.h"
#include "game_setup.h"
#include "motionm.h"
#include "game_items_room_items_decls.h"
#include "game_enemies_type_58_decls.h"
#include "game_enemies_licker_decls.h"
#include "enums/item_id.h"

ItemInfo *ItemSlot_TypeInfo(ItemSlot *a);
void ItemSlot_UseUp(u8 i);


extern u8 gItemTypeById[600];
extern ContentProps gItemTypeProps[];
extern Vec3 D_007186A0;             /* the offset from an actor to where it puts an item down */
extern Vec3 D_007186B0;             /* the offset of a set-off item's flash */
extern f32 D_006E76F0[][4][6];      /* by character and condition; the first is a use count */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: read as a struct member, so
   the value is loaded again after the count is stored. */
typedef struct {
    u8 set;
} OptionByte;
#define OPTION_SET (((OptionByte *)gOptionsHalfRate)->set)

void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s16 *func_005521C0(void *o, f32 *m, f32 *pos, s32 id);
ItemObj *ItemActor_Create(s32 id, s16 frame, s32 x);
f32 Coll_GetFloorSubKind(f32 *pos, u8 *out, s32 want);
void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 kind);
void TimeBomb_GoOff(u8 slot);
void TimeBomb_End(DrawObjFull *o, u16 slot);

/* Moves up to amount from the giving item's count (src) to the receiving item (dst), as much as dst has room for
   (File 2's copy of File 1's ItemSlot_MoveCount in inventory.c).

   When it runs: when a character loads one carried item from another, such as rounds into a gun
   (ItemSlot_MovePairQuantity); the player sees one count go up and the other down.
   Out: 0 when nothing moved; 1 when some did; 3 when src was emptied and used up.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 ItemSlot_TransferCount(ItemSlot *dst, ItemSlot *src, s16 amount) {
    s32 r = 0;
    s16 amt = amount;
    s32 cur;
    s32 max;
    s32 space;

    max = ItemSlot_TypeInfo(dst)->max;
    cur = dst->count;
    space = max - cur;
    if (space < amt) {
        amt = space;
    }
    if (cur < max) {
        if (amt > 0 && src != NULL && src->count > 0) {
            if (amt <= src->count) {
                dst->count += amt;
                src->count -= amt;
            } else {
                dst->count += src->count;
                src->count = 0;
            }
            r = 1;
            if (src->count <= 0) {
                ItemSlot_UseUp(src->index);
                r = 3;
            }
        }
    }
    return r;
}

/* Uses an item once by its kind (File 2's copy of File 1's ItemSlot_UseOnceByKind): an item that changes (row flag
   0x80000) turns into its next item; an item that gets used up (row flag 0x40000) loses one, and the last one goes.

   When the game runs it: when a room's script uses an item the character carries (send_item_operation_if_held), and
   online when another player's machine reports operation 1, "use it once" (Item_RunRemoteOperation).
   In: o, the character; slot, the item slot. Out: 1 when something happened, 0 when not.
   Item 0x2971 (a scenario's own item) changes only in room 31 (0x1F) of its scenario. When the character is run by
   this machine, the scenario's event for the item also starts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Item_UseOnce(DrawObjFull *o, u16 slot) {
    s32 result = 0;
    ItemSlot *item;

    if (o == NULL) {
        return 0;
    }
    item = &gRoomItems[slot];
    if (item->active == 0) {
        return 0;
    }
    if (is_locally_controlled_actor(o) == 1) {
        trigger_scenario_event(item->itemId);
    }
    if (ItemSlot_TypeInfo(item)->flags & 0x80000) {
        if (item->itemId == 0x2971 && o->room != 0x1F) {
            return 0;
        }
        ItemSlot_SetItem(item, ItemSlot_TypeInfo(item)->becomes);
        result = 1;
    } else if (ItemSlot_TypeInfo(item)->flags & 0x40000) {
        item->count--;
        if (item->count <= 0) {
            Char_LetGoOfItem(o, slot);
            Char_TidyItems(o);
            ItemSlot_UseUp(slot);
            result = 1;
        } else {
            result = 1;
        }
    }
    return result;
}

/* Takes a carried item away for good, and the character's other items close up (File 2's copy of File 1's
   ItemSlot_UseUpAndCloseGap).

   When it runs: when a room's script or a job takes an item from a character (Char_ConsumeItemById), and online when
   another machine reports operation 2, "take it out and close the gap" (Item_RunRemoteOperation); the player sees
   the item leave the list.
   In: o, the character; slot, the item slot. Out: nothing.
   When it is the item the scenario keeps count of (the world state's "counted item", which a room script can ask
   about), this player's tally of it goes up by one. When the character is run by this machine, the scenario's event
   for the item also starts.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void ItemSlot_UseUpAndCloseGapF2(DrawObjFull *o, u16 slot) {
    ItemSlot *item;

    if (o != NULL) {
        item = &gRoomItems[slot];
        if (item->active != 0) {
            if (is_locally_controlled_actor(o) == 1) {
                trigger_scenario_event(item->itemId);
            }
            if (item->itemId == gWorldState.countedItem) {
                gWorldState.countedItemUses[o->kind]++;
            }
            Char_LetGoOfItem(o, slot);
            Char_TidyItems(o);
            ItemSlot_UseUp(slot);
        }
    }
}

/* Gives how far the item screen tips an item's model forward or back, in the game's angle units (0x1000 a full turn;
   File 2's copy of File 1's ItemType_GetMenuTurnX in inventory.c); 0 for an item number out of range.
   When it runs: when File 2's item screen sets up the model it shows (func_006C6850, not turned into C yet).

   Games: File 2 only.
   Versions: Japanese. */
u16 func_00589890(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = gItemTypeProps[type].unk2;
    }
    return r;
}

/* Gives how far the item screen tilts an item's model sideways, in the game's angle units (0x1000 a full turn; File
   2's copy of File 1's ItemType_GetMenuTurnZ in inventory.c); 0 for an item number out of range.
   When it runs: when File 2's item screen sets up the model it shows (func_006C6850, not turned into C yet).

   Games: File 2 only.
   Versions: Japanese. */
u16 func_00589920(u16 id) {
    u16 r = 0;
    s16 key;
    s16 type;
    s16 inner;

    if (id >= 10000) {
        inner = id % 100 + 500;
    } else {
        inner = id;
    }
    key = inner;
    if (key >= 0 && key < 600) {
        type = gItemTypeById[key];
        r = gItemTypeProps[type].unk4;
    }
    return r;
}

/* Finds where a character puts an item down: a fixed point in front of it (three numbers kept in the program's data,
   D_007186A0, turned the way it faces), on the floor there.

   When it runs: when a character puts an item down or sets it off in the room (func_00586DD0, the "used in the room"
   effect that Item_UseOnCharacter runs; not turned into C yet).
   In: the first number is passed but never read; o, the character; out, where the point goes. Out: nothing.
   The floor test first asks for floor kind 1; when it finds none, it asks again with 0xFF (any floor kind); with none
   at all, the character's own height is used.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Item_GetDropPoint(s32 unused, DrawObjFull *o, f32 *out) {
    Vec3 v = D_007186A0;
    u8 kind;
    f32 h;

    flvecRotY((f32 *)&v, kWheelTwoPi * (s32)*(u16 *)&o->rot[1] / 65536.0f);
    Vec3_Add((f32 *)&v, (f32 *)&v, (f32 *)o->pos);
    h = Coll_GetFloorHeight((f32 *)&v, &kind, 1);
    if (kind == 0xFF) {
        h = Coll_GetFloorHeight((f32 *)&v, &kind, 0xFF);
    }
    if (kind != 0xFF) {
        v.y = h;
    } else {
        v.y = ((f32 *)o->pos)[1];
    }
    *(Vec3 *)out = v;
}

/* Puts a placed item down in the room: the time bomb (0xA0) and two scenario items (0x2CF4 and 0x2B02) become their
   placed forms (0xA1, 0x2CF7 and 0x2B01). File 1's convert_item_3201_to_3200 does the same for one item.

   What the player sees: the item now lies on the floor at the point. A time bomb goes off after its count runs out:
   3 seconds (90 frames at 30 a second in normal play; 180 at 60) plus 5 frames, plus a number picked by the
   character's body type and health state (the first of that entry's numbers in the table D_006E76F0).
   When the game runs it: when a character places one of these items, and when another player's machine reports it
   (operation 3).
   In: o, the character; slot, the item slot; at, the point. Out: nothing.

   Pieces: change the item and set its count (a timer for the bomb, with a second timer of 10 seconds beside it; for
   item 0x2CF7, one minute, 1800 frames at 30 a second or 3600 at 60, plus the same table number) and who placed it;
   then it is nobody's, marked hidden from pick-up (slot flag 0x200000 on) and not glinting (0x800 off), in the
   character's room, 2 game units above the point; when that room is on screen, its model is made and set on the
   floor.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Item_PutDownPlaced(DrawObjFull *o, u16 slot, f32 *at) {
    ItemSlot *item = &gRoomItems[slot];
    ItemObj *obj;
    s16 uses;

    if (item->active != 0) {
        uses = D_006E76F0[(u8)o->motionGroup][o->condition][0];
        switch (item->itemId) {
        case 0x2CF4:
            ItemSlot_SetItem(item, 0x2CF7);
            item->count = uses + (OPTION_SET ? 0x708 : 0xE10);
            item->place = 0;
            break;
        case 0x2B02:
            ItemSlot_SetItem(item, 0x2B01);
            item->count = ItemSlot_GetFullCount(slot);
            item->place = 0;
            break;
        case ITEM_TIME_BOMB:
            ItemSlot_SetItem(item, 0xA1);
            item->count = uses + (OPTION_SET ? 0x5A : 0xB4) + 5;
            *(s16 *)item->unk26 = OPTION_SET ? 0x12C : 0x258;
            item->place = o->kind + 1;
            break;
        default:
            return;
        }
        item->owner = 0;
        item->flags |= 0x200000;
        item->flags &= ~0x800;
        item->room = o->room;
        *(Vec3 *)item->pos = *(Vec3 *)at;
        item->pos[1] += 2.0f;
        item->unk16 = 0;
        item->unk14 = 0;
        if (gOptionsRoom[0] == (u8)item->room) {
            if ((obj = ItemActor_Create(item->itemId, uses, 1)) != NULL) {
                *(Vec3 *)obj->pos = *(Vec3 *)item->pos;
                obj->flags = item->flags;
                obj->index = item->index;
                item->obj = obj;
                Coll_GetFloorSubKind(obj->pos, obj->unk241, 0xFF);
            }
        }
    }
}

/* A placed time bomb (item 0xA1) goes off: its bang (sound 0x41 of the shared sound set), a flash (effect 3 of the
   effect table, twice as large) and a white light, at a point just off it (a fixed offset kept in the program's
   data, D_007186B0). It then sets the slot's "gone off" flag 0x10000000; TimeBomb_End reads that flag so the end does
   not set the bomb off a second time (this function itself does not check it, so TimeBomb_SetOffNow could set it off
   again).

   When the game runs it: when a player sets the bomb off before its time (TimeBomb_SetOffNow), when its time ends
   (TimeBomb_End), and online when another machine reports operation 6.
   In: slot, the item slot. Out: nothing.
   Name: worked out from what it does (the sound, the flash and the light at a placed time bomb).

   Games: File 2 only.
   Versions: Japanese. */
void TimeBomb_GoOff(u8 slot) {
    ItemSlot *item = &gRoomItems[slot];
    ItemObj *obj;

    if (item->active != 0 && item->itemId == 0xA1) {
        obj = item->obj;
        if (obj != NULL) {
            Vec3 v = D_007186B0;

            request_bank1_sound_no_owner(obj->pos, 0x41);
            Vec3_Add((f32 *)&v, (f32 *)&v, obj->pos);
            spawn_scaled_effect_by_table(2.0f, (f32 *)&v, 3);
            Light_SpawnWhiteAt((f32 *)&v);
            item->flags |= 0x10000000;
        }
    }
}

/* A placed time bomb's time is up: tells the other players' machines (operation 7, naming the player who placed it)
   and ends it here (TimeBomb_End).

   When the game runs it: from File 2's routine for placed items (func_00566E60, not turned into C yet), which counts
   the bomb's time down and calls this at the end.
   In: slot, the item slot. Out: nothing.
   Name: worked out from what it does (a placed time bomb's time running out).

   Games: File 2 only.
   Versions: Japanese. */
void TimeBomb_TimeUp(u8 slot) {
    ItemSlot *item = &gRoomItems[slot];
    u8 who;
    DrawObjFull *o;

    if (item->active != 0 && item->itemId == 0xA1) {
        who = 0;
        o = NULL;
        if (item->place > 0 && item->place < 5) {
            o = &gPlayers[item->place - 1];
            if (o != NULL) {
                who = o->kind;
            }
        }
        Item_SendOperation(slot, who, 7);
        TimeBomb_End(o, slot);
    }
}

/* Ends a placed time bomb (item 0xA1): two effects start at it (effects 8 and 9 of the effect table; which pictures
   they are is not named yet), it goes off when it has not yet (TimeBomb_GoOff), and the item is taken out of the game.

   When the game runs it: when the bomb's time is up (TimeBomb_TimeUp), and when another player's machine reports it
   (operation 7).
   In: o, the player who placed it (or none, NULL); slot, the item slot. Out: nothing.
   Name: worked out from what it does (a placed time bomb ending).

   Games: File 2 only.
   Versions: Japanese. */
void TimeBomb_End(DrawObjFull *o, u16 slot) {
    ItemSlot *item = &gRoomItems[slot];
    ItemObj *obj;
    s16 *e;

    if (item->active != 0 && item->itemId == 0xA1) {
        obj = item->obj;
        if (obj != NULL) {
            e = func_005521C0(o, obj->mat, obj->pos, 8);
            if (e != NULL) {
                e[6] = 5;
            }
            e = func_005521C0(o, obj->mat, obj->pos, 9);
            if (e != NULL) {
                e[6] = 5;
            }
            if (!(item->flags & 0x10000000)) {
                TimeBomb_GoOff(slot);
                item->flags |= 0x10000000;
            }
        }
        item->count = -1;
        *(s16 *)item->unk26 = -1;
        ItemSlot_RemoveActor(slot);
        ItemSlot_Free(slot);
    }
}

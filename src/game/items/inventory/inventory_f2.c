/* FILE 2 ONLY | game > items > inventory > inventory_f2.c */
/* File 2's own item functions: moving counts, using an item once, taking one away, the item screen's turn angles, and
   the placed items (the time bomb and two others): putting them down, the bomb going off, its end.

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
f32 find_floor_with_local_scratch(f32 *pos, u8 *out, s32 want);
void spawn_scaled_effect_by_table(f32 scale, f32 *pos, s32 kind);
void TimeBomb_GoOff(u8 slot);
void TimeBomb_End(DrawObjFull *o, u16 slot);

/* Moves up to amount from src's count to dst, as much as dst has room for (File 2's copy of File 1's
   ItemSlot_MoveCount in inventory.c).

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

/* Uses an item once by its kind (File 2's copy of File 1's ItemSlot_UseOnceByKind): an item that changes
   (flag 0x80000) turns into its next item; an item that gets used up (flag 0x40000) loses one, and the last one goes.

   When the game runs it: when another player's machine reports operation 1 (Item_RunRemoteOperation), and when a
   character uses such an item.
   In: o, the character; slot, the item slot. Out: 1 when something happened, 0 when not.
   Item 0x2971 (not named yet) changes only in room 0x1F. The player at this machine also starts the scenario's event
   for the item.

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

   In: o, the character; slot, the item slot. Out: nothing.
   When it is the item a room script counts (gWorldState.countedItem), this player's count of it goes up by one. The
   player at this machine also starts the scenario's event for the item.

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

/* Gives the item screen's first turn angle for an item's model (File 2's copy of File 1's ItemType_GetMenuTurnX in
   inventory.c); 0 for an item number out of range.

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

/* Gives the item screen's second turn angle for an item's model (File 2's copy of File 1's ItemType_GetMenuTurnZ in
   inventory.c); 0 for an item number out of range.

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

/* Finds where a character puts an item down: a point in front of it (D_007186A0, turned the way it faces), on the
   floor there.

   In: unused, not read; o, the character; out, where the point goes. Out: nothing.
   When no floor is found with the first test, a wider one is tried; with none at all, the character's own height is
   used.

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

/* Puts a placed item down in the room: the time bomb (0xA0) and two other items (0x2CF4, 0x2B02; not named yet)
   become their placed forms (0xA1, 0x2CF7, 0x2B01). File 1's convert_item_3201_to_3200 does the same for one item.

   What the player sees: the item now lies on the floor at the point. A time bomb goes off after its count runs out:
   180 frames (about three seconds; 90 when the game runs at half rate) plus 5, plus a number by the character's kind
   and health state (D_006E76F0).
   When the game runs it: when a character places one of these items, and when another player's machine reports it
   (operation 3).
   In: o, the character; slot, the item slot; at, the point. Out: nothing.

   Pieces: change the item and set its count (a timer for the bomb and item 0x2CF7) and who placed it; then it is
   nobody's, flag 0x200000 on and 0x800 off (lying in the room), in the character's room, 2 units above the point; when
   that room is on screen, its model is made and set on the floor.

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
                find_floor_with_local_scratch(obj->pos, obj->unk241, 0xFF);
            }
        }
    }
}

/* A placed time bomb (item 0xA1) goes off: sound 0x41, a flash (effect 3, twice as large) and a white light, at a
   point near it (D_007186B0). Flag 0x10000000 marks it gone off, so it happens once.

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

/* Ends a placed time bomb (item 0xA1): two effects (8 and 9) start at it, it goes off when it has not yet
   (TimeBomb_GoOff), and the item is taken out of the game.

   When the game runs it: when the bomb's time is up (TimeBomb_TimeUp), and when another player's machine reports it
   (operation 7).
   In: o, the player who placed it (or NULL); slot, the item slot. Out: nothing.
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

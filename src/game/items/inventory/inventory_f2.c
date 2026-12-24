/* FILE 2 ONLY | game > items > inventory > inventory_f2.c */
/* Carried items: picking up, swapping, using up, sending to other players. */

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
void f2_func_0058A9A0(u8 slot);
void RoomItem_BurnOut(DrawObjFull *o, u16 slot);

/* Moves up to a given amount from one item slot to another within the second slot's capacity; returns 0, 1, or 3
   when the source is used up.
   File 2 only. */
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

/* Uses the item once: some turn into another item, some count down and go when empty. 1 when something changed.
   File 1's consume_item_by_type_flags.
   File 2 only. */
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

/* Takes a carried item away for good, counting it for the player when it is the counted one. File 1's
   ItemSlot_UseUpAndCloseGap.
   File 2 only. */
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

/* Returns unk2 of the gItemTypeProps entry for an item id (ids from 10000 on use 500 plus their last two digits); 0
   when
   the id has none.
   File 2 only. */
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

/* Returns unk4 of the gItemTypeProps entry for an item id (ids from 10000 on use 500 plus their last two digits); 0
   when
   the id has none.
   File 2 only. */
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

/* The point in front of the actor where an item is put down, on the floor there.
   File 2 only. */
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

/* Puts a used item 0xA0, 0x2B02 or 0x2CF4 down in the room at a point, turned into its placed form (File 1's
   convert_item_3201_to_3200, with three items).
   File 2 only. */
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

/* Sets off a placed item 0xA1: its sound, flash and light, once.
   File 2 only. */
void f2_func_0058A9A0(u8 slot) {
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

/* Tells the session that a placed item 0xA1 has burnt out, then frees it.
   File 2 only. */
void f2_func_0058AA70(u8 slot) {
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
        RoomItem_BurnOut(o, slot);
    }
}

/* Burns out a placed item 0xA1 and frees it.
   File 2 only. */
void RoomItem_BurnOut(DrawObjFull *o, u16 slot) {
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
                f2_func_0058A9A0(slot);
                item->flags |= 0x10000000;
            }
        }
        item->count = -1;
        *(s16 *)item->unk26 = -1;
        ItemSlot_RemoveActor(slot);
        ItemSlot_Free(slot);
    }
}

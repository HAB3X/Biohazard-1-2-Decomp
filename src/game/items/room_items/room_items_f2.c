/* FILE 2 ONLY | game > items > room items > room_items_f2.c */
/* Items lying in the room: setting them up, placing and drawing them. */

#include "scene.h"
#include "effect.h"
#include "common.h"
#include "world_state.h"
#include "item.h"
#include "options.h"
#include "enemy.h"
#include "actor_f2.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "vu0.h"
#include "collection_f2.h"
#include "game_items_decls.h"
#include "game_rooms_lights_decls.h"
#include "shared_decls.h"
#include "game_items_room_items_types.h"
#include "game_items_room_items_decls.h"
#include "player_38_f2_decls.h"  /* ItemSlot_GetInfo */



extern Light D_3060D8;
extern Vec3 D_006D5C00[];
void publish_base_lighting_block(void);

s16 RoomModel_LoadBlockSet(ItemObj *o, s16 id);
void Actor_DrawByKind(void *o);
void ItemActor_WaitToShow(Obj250L *o);
void Item_SpawnPickUpEffect();

/* One entry of the 0x81-entry table at gItemTypeProps (8 bytes). */
typedef struct {
    s16 value;          /* 0x00 */
    s16 unk2;
    s16 unk4;
    s16 unk6;
} ItemValue;

extern u8 gItemCombos[];
extern u8 D_007175A0[];
extern u8 D_00716770[];
extern u8 gItemTypeById[];
extern ItemValue gItemTypeProps[];
extern u8 D_491146[];

/* Draws a queued effect with the lighting it needs: a white copy of the first light, or the lights nearest it.
   File 2 only. */
void RoomItem_DrawLit(RenderQueueEntry *q) {
    Light l;
    RenderEffect *e;

    e = q->effect;
    memcpy(&l, &D_3060D8, sizeof(Light));
    l.w[3] = 1.0f;
    l.w[2] = 1.0f;
    l.w[1] = 1.0f;
    l.w[11] = 1.0f;
    l.w[10] = 1.0f;
    l.w[9] = 1.0f;
    if (e->flags & 0x20000) {
        publish_base_lighting_block();
        select_top_two_eligible_lights(e->unk200, e->group);
        e->draw(e);
        return;
    }
    if (e->flags & 0x1000) {
        memcpy(&l.w[13], &D_006D5C00[e->unkE], sizeof(Vec3));
        flSetRenderState(0x5A, (u32)&l);
    } else {
        publish_base_lighting_block();
    }
    select_top_two_eligible_lights(e->unk200, e->group);
    e->draw(e);
    if (e->flags & 0x1000) {
        publish_base_lighting_block();
    }
}

/* Makes the thing of an item that starts later: model id, update activate_delayed_item_at_zero, its animation at
   `frame` (half of it at 30 frames a second), and x for Item_SpawnPickUpEffect. Returns NULL
   when there is no thing free.
   File 2 only. */
ItemObj *Item_StartDelayedUpdate(s32 id, s32 frame, void *x) {
    ItemObj *o;

    if ((o = ItemActor_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = Actor_DrawByKind;
    o->unk238 = 0xFF;
    o->update = activate_delayed_item_at_zero;
    o->unk218 = 0.0f;
    RoomModel_LoadBlockSet(o, id);
    o->modelLoaded = 0;
    o->frame = gOptions.halfRate != 0 ? (s16)frame / 2 : (s16)frame;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
    Item_SpawnPickUpEffect(o, x);
    return o;
}

/* Makes the thing of an item in a room: model id, update ItemActor_WaitToShow, its animation at `frame` (half of it
   at 30 frames a second), and x for Item_SpawnPickUpEffect. Returns NULL
   when there is no thing free.
   File 2 only. */
ItemObj *ItemActor_Create(s32 id, s32 frame, void *x) {
    ItemObj *o;

    if ((o = ItemActor_Alloc(1)) == NULL) {
        return NULL;
    }
    o->active = 1;
    o->unk2 = 8;
    o->id = id;
    o->unk4 = 0;
    o->draw = Actor_DrawByKind;
    o->unk238 = 0xFF;
    o->update = ItemActor_WaitToShow;
    o->unk218 = 0.0f;
    RoomModel_LoadBlockSet(o, id);
    o->modelLoaded = 0;
    o->frame = gOptions.halfRate != 0 ? (s16)frame / 2 : (s16)frame;
    o->pos[2] = 0.0f;
    o->pos[1] = 0.0f;
    o->pos[0] = 0.0f;
    o->rot[2] = 0;
    o->rot[1] = 0;
    o->rot[0] = 0;
    o->scale[2] = 1.0f;
    o->scale[1] = 1.0f;
    o->scale[0] = 1.0f;
    flmatInit(o->mat);
    Item_SpawnPickUpEffect(o, x);
    return o;
}

/* Points an item's thing at an item id: its update function, and its model's block set (File 1 finds the model's
   root and copies its bone matrices instead).
   File 2 only. */
void rebind_room_item_to_id(ItemObj *o, u16 id) {
    if (o != NULL) {
        o->id = id;
        o->update = D_006D5C30[ItemSlot_GetInfo(o->index)->unk14];
        if (RoomModel_LoadBlockSet(o, id) >= 0) {
            o->modelLoaded = 1;
        } else {
            o->modelLoaded = 0;
        }
    }
}

/* Clears the room's item tables for a new scene: the items, the item type and combination tables, the 0x81 default
   values (0x32 each), and the fact words; then marks the last-picked id (0x491190) as none.
   File 2 only. */
void RoomItems_ClearAll(void) {
    s32 i;

    memset(gRoomItems, 0, 0x3C00);
    gItemSlotsUsed = 0;
    D_0023BF6C = 0;
    memset(gItemCombos, 0, 0x300);
    memset(D_007175A0, 0, 0x40);
    memset(gItemInfo, 0, 0xC18);
    memset(D_00716770, 0, 0x204);
    memset(gItemTypeById, 0xFF, 0x258);
    for (i = 0; i < 129; i++) {
        gItemTypeProps[i].value = 0x32;
        gItemTypeProps[i].unk4 = 0;
        gItemTypeProps[i].unk2 = 0;
        gItemTypeProps[i].unk6 = 0;
    }
    memset(D_491146, 0, 0x20);
    for (i = 3; i >= 0; i--) {
        gWorldState.countedItemUses[i] = 0;
    }
    gWorldState.countedItem = 0xFFFF;
}

/* Empty function.
   File 2 only. */
void func_00566D90(void) {
}

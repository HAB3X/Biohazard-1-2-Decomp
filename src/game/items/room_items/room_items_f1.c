/* FILE 1 ONLY | game > items > room items > room_items_f1.c */
/* GAME.BIN: File 1's seven copies of one function: each runs Effect_ReleaseParts
   (effects.c)
   and then Effect_Free (pools.c) on the object given, the shape of a matched decomp.me scratch
   (decomp.me/scratch/27Fn0). */

#include "common.h"
#include "object.h"
#include "scene.h"
#include "thing.h"
#include "effect.h"
#include "effect.h"
#include "effect.h"
#include "vu0.h"
#include "collection_f2.h"
#include "low_detail_zombie.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_rooms_lights_decls.h"
#include "game_items_room_items_types.h"



extern Light D_3060D8;
extern Vec3 D_006D5C00[];

/* Draws a queued item object with the lighting it needs: a white copy of the first light, or the lights nearest it.
   File 1 only. */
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
/* An item spot: height bounds, the character it is for, the item and the message. */
typedef struct {
    u8 unk0[0x20];
    s32 top;            /* 0x20 */
    s32 bottom;         /* 0x24 */
    u8 unk28[0xC];
    DrawObjFull *who;   /* 0x34 */
    u8 unk38[8];
    s32 item;           /* 0x40 */
    u8 unk44[6];
    u16 msg;            /* 0x4A */
} ItemSpotActor;

extern f32 D_006E76E0[];

s32 test_zone_who_matches(ItemSpotActor *z, DrawObjFull *o);
s32 Item_CanTake(u16 who, u8 item);

/* Sets the pending pick-up and its height band on the character in an item spot.
   File 1 only. */
void request_take_item_from_zone(ItemSpotActor *a);
/* 4 words in the prologue: the original tests a0 for NULL and copies it to s1 after loading a->who; this copies first
   and tests s1
   File 1 only. */
#ifdef NON_MATCHING
void request_take_item_from_zone(ItemSpotActor *a) {
    DrawObjFull *o;
    s32 i;
    f32 h;

    if (a == NULL) {
        return;
    }
    o = a->who;
    if (!test_zone_who_matches(a, o)) {
        if (a->msg != 0xFFFF) {
            TimedText_ShowMode0WithPriority(a->msg, 0x3C, 3);
        }
        return;
    }
    o->pickUpAsked = 1;
    o->pickUpItem = a->item;
    h = 0.5f * (f32)(a->bottom + a->top) - o->pos[1];
    for (i = 0; i < 4; i++) {
        if (h < D_006E76E0[i]) {
            break;
        }
    }
    o->pickUpHeight = i;
    if (!Item_CanTake(o->kind, a->item)) {
        o->pickUpAsked = 3;
    }
}
#endif

#include "game.h"
#include "item.h"
#include "engine_maths_decls.h"
#include "game_items_decls.h"

void Actor_DrawByKind(void *o);
void activate_delayed_item_at_zero(void *o);

/* Starts an item thing for model id with a delayed update, its animation frame halved at the game's slow speed.
   File 1 only. */
ItemObj *Item_StartDelayedUpdate(s32 id, s32 frame) {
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
    o->model = RoomModel_FindRoot(id);
    o->modelLoaded = 0;
    o->frame = *(u8 *)0x30659C != 0 ? (s16)frame / 2 : (s16)frame;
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
    return o;
}
#include "item.h"
#include "model.h"
#include "motionm.h"
#include "engine_maths_decls.h"
#include "game_items_room_items_decls.h"

extern void *D_006D5C30[];
ItemInfo *ItemSlot_GetInfo(u8 i);

/* Points an item's thing at an item id: its update function and its bone matrices from the room's model.
   File 1 only. */
void rebind_room_item_to_id(ItemObj *o, u16 id) {
    s32 i;

    if (o != NULL) {
        o->id = id;
        o->update = D_006D5C30[ItemSlot_GetInfo(o->index)->unk14];
        o->model = RoomModel_FindRoot(id);
        if (o->model >= 0) {
            o->modelLoaded = 1;
            for (i = 0; i < D_0039A3D0.count[o->model]; i++) {
                o->partOn[i] = 1;
                o->parts[i] = D_0039A3D0.world[o->model][i];
            }
        } else {
            o->modelLoaded = 0;
        }
    }
}

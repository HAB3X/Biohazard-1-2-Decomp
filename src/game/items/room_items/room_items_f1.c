/* FILE 1 ONLY | game > items > room items > room_items_f1.c */
/* File 1's own item functions: drawing an item with the lights near it, and starting an item object that appears after
   a wait. */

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

/* Draws one item model that RoomItems_DrawAll queued by camera distance, lit by the two lights nearest it. A carried
   item (flag 0x20000, "in a hand") uses the normal scene light plus those two; an item lit by its glint (flag 0x1000)
   is lit by a white copy of the first scene light pointed along one of the directions in the table D_006D5C00, picked
   by which of the glint's four frames it is (byte 0xE).
   Runs once a frame for each such item, when the queue is drawn. */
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

#include "game.h"
#include "item.h"
#include "engine_maths_decls.h"
#include "game_items_decls.h"

void Actor_DrawByKind(void *o);
void activate_delayed_item_at_zero(void *o);

/* Starts an item object for model id that appears only after a wait (activate_delayed_item_at_zero counts it down).
   When it runs: when a room script puts an item back with a wait (ItemPlace_PutBack); the player sees the item
   appear when the wait is over.
   In: frame, the wait in sixtieths of a second (halved into frames in normal play, when the half-rate setting is on;
   the code reads that setting, File 1's gOptions.halfRate, by its bare address 0x30659C). Out: the object, or nothing
   (NULL) when none is free. */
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
    o->frame = gOptionsHalfRate[0] != 0 ? (s16)frame / 2 : (s16)frame;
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

/* Changes the model an item object shows to model id: the function that moves it each frame (picked by the item row's
   kind from the table D_006D5C30) and the places of its movable parts, from the room's model list. With no such model
   the object is marked as having none.
   When it runs: when an item turns into another item (ItemSlot_SetItem), so its model changes with it. */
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

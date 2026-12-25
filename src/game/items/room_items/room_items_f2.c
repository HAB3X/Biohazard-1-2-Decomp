/* FILE 2 ONLY | game > items > room items > room_items_f2.c */
/* File 2's own item functions: drawing an item with the lights near it, starting item objects (at once or after a
   wait), changing an item object's model, and clearing every item table when a scenario starts.

   Games: File 2 only.
   Versions: Japanese. */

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

/* Draws one item model that RoomItems_DrawAll queued by camera distance, lit by the two lights nearest it. A carried
   item (flag 0x20000, "in a hand") uses the normal scene light plus those two; an item lit by its glint (flag 0x1000)
   is lit by a white copy of the first scene light pointed along one of the directions in the table D_006D5C00,
   picked by the item's own number at byte 0xE.
   Runs once a frame for each such item, when the queue is drawn.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts an item object for model id that appears only after a wait (activate_delayed_item_at_zero counts it down).
   When it runs: when a room script puts an item back with a wait (ItemPlace_PutBack); the player sees the item
   appear when the wait is over.
   In: frame, the wait in sixtieths of a second (halved into frames in normal play, 30 a second); x, passed on to
   Item_SpawnPickUpEffect (not turned into C yet: File 2's starter for the effect some items carry where they lie, as
   File 1's Item_SpawnPickUpEffect).
   Out: the object, or nothing (NULL) when none is free.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Starts the object of an item lying in the room for model id, hidden until its wait ends (ItemActor_WaitToShow).
   When it runs: when a character puts a placed item down (Item_PutDownPlaced); the player sees it appear on the
   floor once the wait ends.
   In: frame, the wait in sixtieths of a second (halved into frames in normal play, 30 a second); x, passed on to
   Item_SpawnPickUpEffect (File 2's starter for the effect some items carry where they lie; see
   Item_StartDelayedUpdate).
   Out: the object, or nothing (NULL) when none is free.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Changes the model an item object shows to model id: the function that moves it each frame (picked by the item row's
   kind from the table D_006D5C30) and its model's parts (RoomModel_LoadBlockSet). With no such model the object is
   marked as having none.
   When it runs: when an item turns into another item (ItemSlot_SetItem), so its model changes with it.

   How the games differ: File 1 finds the model in the room's model list and copies the places of its movable parts
   instead.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* Empties every item table as a scenario starts (Item_ReloadRoom): the 256 item slots, the combinations, the item
   rows, the table that turns an item number into its kind (0xFF: none), the 129 item screen display rows (model size
   50, half size, and no turns), the 32 bytes of picked-up marks (D_491146), and the scenario's "counted item": each
   player's tally goes to 0 and no item is counted (item number 0xFFFF).
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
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

/* An empty function: does nothing. A File 2 script routine (func_00674190) calls it; the original program has it, so
   it stays to rebuild the original exactly.

   Games: File 2 only.
   Versions: Japanese. */
void func_00566D90(void) {
}

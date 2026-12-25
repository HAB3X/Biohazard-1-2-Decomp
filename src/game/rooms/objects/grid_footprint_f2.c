/* FILE 2 ONLY | game > rooms > objects > grid_footprint_f2.c */
/* GAME.BIN (File 2 only): File 2's copies of objects_f1.c's Grid_BuildFootprintQuad and Grid_Disable, and two small
   resets of room objects players push (boxes, cabinets).

   Games: File 2 only.
   Versions: Japanese. */

#include "thing.h"
#include "common.h"
#include "object.h"
#include "options.h"
#include "vu0.h"
#include "actor_step.h"
#include "roomslot.h"
#include "game_rooms_objects_types.h"
#include "player_start_action_steps_decls.h"





extern UnitQuad D_006E5860; /* the four corners of a square one unit wide, round its middle */

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);



extern u8 D_00470BB0[]; /* each model slot's resting pose, 64 bytes (one 4 x 4 matrix) each */

RoomExtraSlot *Grid_FindById(s8 id);
void Model_ClearSlotFlag(u8 n);
s32 Zone_Free();
s32 ItemActor_Free(void *o);

extern RoomExtraSlot gRoomObjects[16];

/* The four corners (x, z) of the floor room object obj covers, turned the way it faces, into out (as objects_f1.c's).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Grid_BuildFootprintQuad(RoomExtraSlot *obj, MapPoint *out) {
    f32 offset[3];
    f32 pos[3];
    f32 rot[16];
    UnitQuad unit;
    f32 sx;
    f32 sz;
    s32 i;
    f32 *offY;
    f32 *offZ;
    f32 *posZ;

    unit = D_006E5860;
    if (obj == NULL || obj->used == 0) {
        return;
    }
    /* its width and depth in game units (squares of 50), and its middle */
    sx = 50.0f * obj->w;
    sz = 50.0f * obj->h;
    Grid_GetPos(pos, obj);
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the loop keeps the
       addresses of offset[1], offset[2] and pos[2] in registers. */
    /* each corner: sized, turned by its quarter turns (dir; << 14 makes 0x4000 each) and moved to its middle */
    for (i = 0, offY = &offset[1], offZ = &offset[2], posZ = &pos[2]; i < 4; i++) {
        Mtx_SetAngles(0, obj->dir << 14, 0, (Mat44 *)rot);
        offset[0] = sx * unit.p[i].x;
        *offY = 0;
        *offZ = sz * unit.p[i].z;
        flvecApplyMat33_2(offset, rot);
        out[i].x = pos[0] + offset[0];
        out[i].z = *posZ + *offZ;
    }
}

/* Takes room object id out of the room (as objects_f1.c's): not placed, its model slot's pose put back, its model
   and three areas freed, and the room's walls rebuilt without it. A room script runs it (scripts_11_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Grid_Disable(s8 id) {
    RoomExtraSlot *obj;
    u8 slot;
    GridModel *model;

    obj = Grid_FindById(id);
    if (obj == NULL || obj->used == 0) {
        return;
    }
    obj->flags &= ~1; /* not placed */
    model = (GridModel *)obj->obj;
    if (model != NULL) {
        if (model->flags & 8) { /* its model uses a shared model slot: give the slot back its pose */
            slot = resolve_resource_byte_id_table32(model->modelId);
            Model_ClearSlotFlag(slot);
            *(Mat44 *)(D_00470BB0 + (slot << 6)) = model->pose;
        }
        /* its three areas */
        if (obj->area != 0) {
            Zone_Free(obj->area);
        }
        if (obj->sideAreaA != 0) {
            Zone_Free(obj->sideAreaA);
        }
        if (obj->sideAreaB != 0) {
            Zone_Free(obj->sideAreaB);
        }
        ItemActor_Free(obj->obj);
        obj->obj = NULL;
    }
    Grid_AddAllCollision();
}

/* Clears two bytes of each of the 16 room objects in use: the side a second player claimed (helperSide) and byte 0x28.
   Name: worked out from what it does (a guess: it ends any push in the room).
   Games: File 2 only.
   Versions: Japanese. */
void Grid_ClearPushes(void) {
    s32 i;
    RoomExtraSlot *s;

    for (i = 0, s = gRoomObjects; i < 16; i++, s++) {
        if (s->used != 0) {
            s->helperSide = 0;
            s->unk28 = 0;
        }
    }
}

/* Sets flag 0x80 on room object i when it is in use (only the low 5 bits of i count).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Grid_MarkFlag80(u8 i) {
    RoomExtraSlot *s = &gRoomObjects[i & 0x1F];

    if (s->used != 0) {
        s->flags |= 0x80;
    }
}

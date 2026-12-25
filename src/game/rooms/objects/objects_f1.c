/* FILE 1 ONLY | game > rooms > objects > objects_f1.c */
/* GAME.BIN (File 1 only): room objects players push or climb (boxes, cabinets).

   - Grid_BuildFootprintQuad: the four corners of the floor an object covers.
   - Grid_Disable: takes an object out of the room (a room script does it).
   - Grid_RebuildOccupancy (a NON_MATCHING draft; grid_occupancy_f1.c has the matching one): which grid squares
     characters stand on.
   - Grid_EntryHalfHeight and Grid_ExitHalfHeight: how high a player climbs onto an object, or down from one.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "roomslot.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "game_rooms_objects_types.h"
#include "player_start_action_steps_decls.h"
#include "objects_f1_decls.h"

extern UnitQuad D_006E5860; /* the four corners of a square one unit wide, round its middle */

void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

extern u8 D_00470BB0[]; /* each model slot's resting pose, 64 bytes (one 4 x 4 matrix) each */

RoomExtraSlot *Grid_FindById(s8 id);
void Model_ClearSlotFlag(u8 n);
s32 Zone_Free();
s32 ItemActor_Free(void *o);
extern FootprintOffsets D_006E5880;     /* the eight points around an actor that count as its footprint (x, z) */
extern u32 D_00710C00[][3];             /* the grid's squares taken this frame: 96 rows of 96 bits, one per square */
extern u32 D_00711080[96][3];           /* the grid's squares the room itself takes */
extern f32 D_00395EA4[];                /* the height of the grid's floor, in game units */
extern u8 gPlayers[8][0x10E0];
extern u8 gNpcPool[10][0x1170];
extern u8 gEnemyPool[50][0xD90];
s32 Grid_GetCell(s32 *xy, f32 *pos);

/* Byte 1 of each room object kind's row (gRoomObjTypes is 8 bytes a row, at 0x00716000): how many players may
   stand on an object of that kind at once. */
typedef struct {
    s8 v;
    u8 pad[7];
} Cap8;
extern RoomExtraSlot gRoomObjects[32];
extern Cap8 D_00716001[];
void Grid_IncrementCount(s32 id);
s32 Grid_FindUnder(u8 *area, f32 *pos);

/* The four corners (x, z) of the floor room object obj covers, turned the way it faces, into out. Nothing when obj is
   not in use. The callers use the corners to make the object's areas.
   Name: worked out from what it does.
   Games: File 1 only.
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
    /* each corner: the unit square's corner, sized, turned by its quarter turns (dir; << 14 makes 0x4000 each) and
       moved to its middle */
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

/* Takes room object id out of the room: clears its placed flag, puts its model slot's resting pose back, frees the
   model and the object's three areas (the places a player can reach it from), and rebuilds the room's walls without
   it. A room script runs it (scripts_f1.c).
   Name: worked out from what it does.
   Games: File 1 only.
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
/* NOT USED BY THE BUILD: grid_occupancy_f1.c has the matching Grid_RebuildOccupancy. This draft is the same
   function with other loop pointers. same 258 instructions, 25 words differ: the loop indexes and footprint pointers
   land in other saved registers. */
#ifdef NON_MATCHING
#define MARK_OCCUPIED_CELLS(o)                                                                  \
    if ((o)->active != 0 && (o)->visible != 0 &&                                                \
        (s32)(1.0f + ((o)->pos[1] - D_00395EA4[0])) / 50 == 0) {                                \
        pz = &(o)->pos[2];                                                                      \
        px = &(o)->pos[0];                                                                      \
        for (k = 0; k < 8; k++) {                                                               \
            probe[0] = *px + offsets.v[k][0];                                                   \
            *probeZ = *pz + offsets.v[k][1];                                                   \
            if (Grid_GetCell(cell, probe) != 0) {                                            \
                D_00710C00[cell[0]][*column >> 5] |= 1 << (*column & 0x1F);                     \
            }                                                                                   \
        }                                                                                       \
    }

/* Which grid squares are taken: the room's own, then every square a player, NPC or enemy stands on (see
   grid_occupancy_f1.c).
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_RebuildOccupancy(void) {
    FootprintOffsets offsets = D_006E5880;
    s32 i;
    s32 cell[2];
    f32 *probeZ;
    s32 k;
    f32 *pz;
    f32 probe[3];
    s32 *column;
    f32 *px;

    memcpy(D_00710C00, D_00711080, 0x480);
    i = 0;
    probeZ = &probe[2];
    column = &cell[1];
    for (; i < 8; i++) {
        Occupant *o = (Occupant *)gPlayers[i];
        MARK_OCCUPIED_CELLS(o)
    }
    for (i = 0; i < 10; i++) {
        Occupant *o = (Occupant *)gNpcPool[i];
        MARK_OCCUPIED_CELLS(o)
    }
    for (i = 0; i < 50; i++) {
        Occupant *o = (Occupant *)gEnemyPool[i];
        MARK_OCCUPIED_CELLS(o)
    }
}
#endif

/* How far player t climbs to get onto room object id: half the steps (of 50 game units) from t's level up to the
   object's top (d). Unless the session is in sub-mode 1 or 2 (is_session_submode_1_or_2), it also counts one more
   player on the object (Grid_IncrementCount). Runs when a player
   asks to climb on (action_checks.c); 0 stops the climb: the object is not in use, is being moved (flag 2), or has
   as many players on it as its kind allows.
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
s8 Grid_EntryHalfHeight(s32 id, Actor *t) {
    RoomExtraSlot *e = &gRoomObjects[(u8)id & 0x1F];
    s8 r = 0;
    s32 d;

    if (e == NULL || e->used == 0) {
        return 0;
    }
    if (e->flags & 2) {
        return 0;
    }
    if (e->standing < D_00716001[e->kind].v) { /* room for one more player on it */
        if (is_session_submode_1_or_2() == 0) {
            Grid_IncrementCount(id);
        }
        /* the object's top level minus the player's level (its height over the floor, in steps of 50 units) */
        d = e->d - (s8)((s32)(1.0f + (t->pos[1] - D_00395EA4[0])) / 50);
        r = d / 2;
    }
    return r;
}

/* How far player t climbs down from the room object under it: half its level above the floor (in steps of 50 game
   units). Unless the session is in sub-mode 1 or 2, it also counts one player fewer on that object
   (Grid_DecrementCount). Runs when a player asks to
   climb down (action_checks.c); 0 stops it: t is on the floor, or the object under it is not in use or has no one on
   it.
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
s32 Grid_ExitHalfHeight(Actor *t) {
    u8 id = 0xFF;
    s8 h = (s32)(1.0f + (t->pos[1] - D_00395EA4[0])) / 50;
    RoomExtraSlot *e;

    if (h <= 0) {
        return 0;
    }
    Grid_FindUnder(&id, t->pos);
    /* @bug: id is unsigned, so this never catches the 0xFF of "no object found"; entry 0x1F is used instead. */
    if (id < 0) {
        return 0;
    }
    e = &gRoomObjects[id & 0x1F];
    if (e->used == 0 || e->standing <= 0) {
        return 0;
    }
    if (is_session_submode_1_or_2() == 0) {
        Grid_DecrementCount(id);
    }
    return (s8)(h / 2);
}

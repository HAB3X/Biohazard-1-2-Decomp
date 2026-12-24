/* FILE 1 ONLY | game > rooms > objects > objects_f1.c */
/* Objects in the room, the grid they stand on, and pushing them. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "game_rooms_objects_types.h"
#include "player_start_action_steps_decls.h"
#include "objects_f1_decls.h"

typedef struct {
    s8 active;
    u8 pad1[0x13];
    u16 heading;
    u8 pad16[9];
    s8 halfWidth;
    u8 pad20;
    s8 halfDepth;
} QuadObject;




extern UnitQuad D_006E5860;

void Grid_GetPos(f32 *out, QuadObject *o);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);

typedef struct {
    s8 used;
    u8 pad1[0x23];
    s32 flags;
    u8 *model;
    s32 soundA;
    s32 soundB;
    s32 soundC;
} GridObject;


extern u8 D_00470BB0[];

GridObject *Grid_FindById(s8 id);
void Model_ClearSlotFlag(u8 n);
s32 Zone_Free();
s32 ItemActor_Free(void *o);
/* The front of every actor record (players, NPCs, things): in use, visible, and where it stands. */


extern FootprintOffsets D_006E5880;     /* the eight points around an actor that count as its footprint (x, z) */
extern u32 D_00710C00[][3];             /* the room grid's cells in use this frame: a bit per row cell */
extern u32 D_00711080[96][3];           /* the room grid's cells the room itself takes */
extern f32 D_00395EA4[];                /* the room's floor height */
extern u8 gPlayers[8][0x10E0];
extern u8 gNpcPool[10][0x1170];
extern u8 gEnemyPool[50][0xD90];
s32 Grid_GetCell(s32 *xy, f32 *pos);
/* Each frame, starts the combined room grid from the room's own cells and adds the cells every player, NPC and thing
   stands on. */

typedef struct {
    s8 used;
    u8 pad1[3];
    u16 type;
    u8 pad6[0x1B - 6];
    s8 count;
    u8 pad1C[4];
    s8 base;
    u8 pad21[3];
    s32 flags;
    u8 pad28[0x3C - 0x28];
} GridPartEntry;
typedef struct {
    s8 v;
    u8 pad[7];
} Cap8;
extern GridPartEntry gRoomObjects[];
extern Cap8 D_00716001[];
void Grid_IncrementCount(s32 id);
s32 Grid_FindUnder(u8 *area, f32 *pos);

/* Builds the four corners of a grid object's footprint, turned by its heading, as map coordinates.
   File 1 only. */
void Grid_BuildFootprintQuad(QuadObject *obj, MapPoint *out) {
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
    if (obj == NULL || obj->active == 0) {
        return;
    }
    sx = 50.0f * obj->halfWidth;
    sz = 50.0f * obj->halfDepth;
    Grid_GetPos(pos, obj);
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the loop keeps the
       addresses of offset[1], offset[2] and pos[2] in registers. */
    for (i = 0, offY = &offset[1], offZ = &offset[2], posZ = &pos[2]; i < 4; i++) {
        Mtx_SetAngles(0, obj->heading << 14, 0, (Mat44 *)rot);
        offset[0] = sx * unit.p[i].x;
        *offY = 0;
        *offZ = sz * unit.p[i].z;
        flvecApplyMat33_2(offset, rot);
        out[i].x = pos[0] + offset[0];
        out[i].z = *posZ + *offZ;
    }
}

/* Switches a grid object off, frees its model and sounds, and rebuilds the room's collision.
   File 1 only. */
void Grid_Disable(s8 id) {
    GridObject *obj;
    u8 slot;
    GridModel *model;

    obj = Grid_FindById(id);
    if (obj == NULL || obj->used == 0) {
        return;
    }
    obj->flags &= ~1;
    model = (GridModel *)obj->model;
    if (model != NULL) {
        if (model->flags & 8) {
            slot = resolve_resource_byte_id_table32(model->modelId);
            Model_ClearSlotFlag(slot);
            *(Mat44 *)(D_00470BB0 + (slot << 6)) = model->pose;
        }
        if (obj->soundA != 0) {
            Zone_Free(obj->soundA);
        }
        if (obj->soundB != 0) {
            Zone_Free(obj->soundB);
        }
        if (obj->soundC != 0) {
            Zone_Free(obj->soundC);
        }
        ItemActor_Free(obj->model);
        obj->model = NULL;
    }
    Grid_AddAllCollision();
}
#ifdef NON_MATCHING /* same 258 instructions, 25 words differ: the loop indexes and footprint pointers land in other
                      saved registers */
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

/* Restores the room grid's cells from their saved copy, then marks the cells that each player, NPC and enemy
   stands on.
   File 1 only. */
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

/* Returns half the difference between a grid object's base height and the actor's height above D_00395EA4, in units of
   50, and offline counts the object's use; 0 when the object is unused, disabled or full.
   File 1 only. */
s8 Grid_EntryHalfHeight(s32 id, Actor *t) {
    GridPartEntry *e = &gRoomObjects[(u8)id & 0x1F];
    s8 r = 0;
    s32 d;

    if (e == NULL || e->used == 0) {
        return 0;
    }
    if (e->flags & 2) {
        return 0;
    }
    if (e->count < D_00716001[e->type].v) {
        if (is_session_submode_1_or_2() == 0) {
            Grid_IncrementCount(id);
        }
        d = e->base - (s8)((s32)(1.0f + (t->pos[1] - D_00395EA4[0])) / 50);
        r = d / 2;
    }
    return r;
}

/* Returns half the actor's height above D_00395EA4, in units of 50, and offline takes back one use of the grid object
   under it; 0 when the actor is not above that height or the object is not in use.
   File 1 only. */
s32 Grid_ExitHalfHeight(Actor *t) {
    u8 id = 0xFF;
    s8 h = (s32)(1.0f + (t->pos[1] - D_00395EA4[0])) / 50;
    GridPartEntry *e;

    if (h <= 0) {
        return 0;
    }
    Grid_FindUnder(&id, t->pos);
    /* @bug: id is unsigned, so this never catches the 0xFF of "no object found"; entry 0x1F is used instead. */
    if (id < 0) {
        return 0;
    }
    e = &gRoomObjects[id & 0x1F];
    if (e->used == 0 || e->count <= 0) {
        return 0;
    }
    if (is_session_submode_1_or_2() == 0) {
        Grid_DecrementCount(id);
    }
    return (s8)(h / 2);
}

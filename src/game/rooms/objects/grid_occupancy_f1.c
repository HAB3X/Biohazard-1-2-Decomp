/* FILE 1 ONLY | game > rooms > objects > grid_occupancy_f1.c */
/* Objects in the room, the grid they stand on, and pushing them. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "game.h"
#include "job.h"
#include "item.h"
#include "message.h"
#include "gamedecl.h"
#include "actor_step.h"
#include "collection_f2.h"
#include "enemy_ai.h"
#include "game_rooms_objects_decls.h"
#include "game_rooms_objects_types.h"
#include "game_rooms_objects_f1_decls.h"

/* One of the room's grid objects (0x3C bytes each, 32 of them). */
typedef struct {
    s8 used;            /* 0x00 */
    u8 room;            /* 0x01 */
    u8 pad2[0x1A - 2];
    u8 sides;           /* 0x1A: which sides it is reached from */
    u8 unk1B;
    s8 push;            /* 0x1C: how long it has been pushed */
    u8 move;            /* 0x1D: the way it is pushed */
    u8 unk1E;           /* 0x1E: the way it is claimed from the second input */
    u8 pad1F[0x24 - 0x1F];
    s32 flags;          /* 0x24 */
    void *obj;          /* 0x28: its thing */
    u8 pad2C[0x3C - 0x2C];
} GridPart3C;

extern GridPart3C gRoomObjects[];

GridPart3C *Grid_FindById(s8 id);
void Grid_MakeActor(GridPart3C *o);


/* The front of every actor record (players, NPCs, things): in use, visible, and where it stands. */


extern FootprintOffsets D_006E5880;     /* the eight points around an actor that count as its footprint (x, z) */
extern u32 D_00710C00[][3];             /* the room grid's cells in use this frame: a bit per row cell */
extern u32 D_00711080[96][3];           /* the room grid's cells the room itself takes */
extern f32 D_00395EA4[];                /* the room's floor height */
extern u8 gNpcPool[10][0x1170];
extern u8 gEnemyPool[50][0xD90];

/* Written this way so it rebuilds the original exactly; the game plays the same. match: a macro, not a function: the
   original writes the marking out for each list. It works on the caller's offsets, k, cell, probe, pz and row. */
/* Marks the grid cells under an actor's footprint, when it stands near the floor. */
#define MARK_OCCUPIED_CELLS(actor)                                                                                  \
    do {                                                                                                            \
        Occupant *o = (Occupant *)(actor);                                                                          \
        f32 *x;                                                                                                     \
        f32 *z;                                                                                                     \
                                                                                                                    \
        if (o->active != 0 && o->visible != 0 && (s32)(1.0f + (o->pos[1] - D_00395EA4[0])) / 50 == 0) {             \
            for (k = 0, x = &o->pos[0], z = &o->pos[2]; k < 8; k++) {                                               \
                probe[0] = *x + offsets.v[k][0];                                                                    \
                *pz = *z + offsets.v[k][1];                                                                         \
                if (Grid_GetCell(cell, probe) != 0) {                                                            \
                    D_00710C00[cell[0]][*row >> 5] |= 1 << (*row & 0x1F);                                           \
                }                                                                                                   \
            }                                                                                                       \
        }                                                                                                           \
    } while (0)

/* Marks the grid object with the given id as placed and, when it belongs to the current room and has no thing yet,
   makes its thing; then rebuilds the collision.
   File 1 only. */
void Grid_EnableById(s8 id) {
    GridPart3C *o;

    o = Grid_FindById(id);
    if (o == NULL || o->used == 0) {
        return;
    }
    o->flags |= 1;
    if (o->room == gOptionsRoom[0] && o->obj == NULL) {
        Grid_MakeActor(o);
    }
    Grid_AddAllCollision();
}

/* Each frame, starts the combined room grid from the room's own cells and adds the cells every player, NPC and thing
   stands on.
   File 1 only. */
void Grid_RebuildOccupancy(void) {
    FootprintOffsets offsets = D_006E5880;
    s32 i;
    s32 k;
    s32 cell[2];
    f32 probe[3];
    f32 *pz;
    s32 *row;

    memcpy(D_00710C00, D_00711080, 0x480);
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: pointers to probe z and
       the cell column, set with the first loop's counter */
    for (i = 0, pz = &probe[2], row = &cell[1]; i < 8; i++) {
        MARK_OCCUPIED_CELLS(&gPlayers[i]);
    }
    for (i = 0; i < 10; i++) {
        MARK_OCCUPIED_CELLS(gNpcPool[i]);
    }
    for (i = 0; i < 50; i++) {
        MARK_OCCUPIED_CELLS(gEnemyPool[i]);
    }
}

/* Claims the object's secondary direction for the heading angle when the session mode allows it and the object is
   free (neither flag 0x10 nor 0x20): returns 1 when the claim is held.
   File 1 only. */
s8 Grid_ClaimSecondaryDirection(u8 id, u16 angle) {
    GridPart3C *o;
    s8 r;
    u8 m;

    r = 0;
    if (is_session_submode_1_or_2() == 0) {
        return 0;
    }
    o = &gRoomObjects[id & 0x1F];
    if (o->used == 0) {
        return 0;
    }
    if (o->flags & 0x30) {
        return 0;
    }
    m = (1 << (((s32)angle + 0x2000) / 0x4000 & 3)) & o->sides;
    if (m != 0) {
        if (o->unk1E == 0) {
            o->unk1E = m;
            r = 1;
        }
        if (o->unk1E == m) {
            r = 1;
        }
    }
    return r;
}

/* Counts one more frame of a push on the object's primary direction for the heading angle (quarter turns, rounded),
   latching the direction on the first frame.
   File 1 only. */
void Grid_CountPush(u8 id, u16 angle) {
    GridPart3C *o;
    u8 m;

    o = &gRoomObjects[id & 0x1F];
    if (o == NULL || o->used == 0) {
        return;
    }
    m = (1 << (((s32)angle + 0x2000) / 0x4000 & 3)) & o->sides;
    if (o->move == 0) {
        o->move = m;
    }
    if (o->move == m) {
        o->push++;
    }
}

/* Clears an active room grid slot's secondary direction claim.
   File 1 only. */
void Grid_ClearSecondaryClaim(u8 slot) {
    GridPart3C *s = &gRoomObjects[slot & 0x1F];

    if (s->used != 0) {
        s->unk1E = 0;
    }
}

/* Lets the object's push count run down by one frame; when it reaches zero (or flag 2 is set) clears flag 2 and the
   latched direction.
   File 1 only. */
void Grid_DecayPush(u8 id) {
    GridPart3C *o;

    o = &gRoomObjects[id & 0x1F];
    if (o == NULL || o->used == 0) {
        return;
    }
    if (o->push > 0) {
        o->push--;
    }
    if ((o->flags & 2) || o->push == 0) {
        o->flags &= ~2;
        o->move = 0;
    }
}

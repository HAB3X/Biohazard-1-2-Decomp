/* FILE 1 ONLY | game > rooms > objects > grid_occupancy_f1.c */
/* GAME.BIN (File 1 only): room objects players push (boxes, cabinets) and the squares of the room's grid that people
   stand on.

   - Grid_EnableById puts an object back in the room (a script can take one away and bring it back).
   - Grid_RebuildOccupancy marks which grid squares players, NPCs and enemies stand on, so an object is
     not pushed onto someone.
   - The four push counters: a player pushing from one side (Grid_CountPush, Grid_DecayPush), and a second player
     claiming a side to help (Grid_ClaimSecondaryDirection, Grid_ClearSecondaryClaim).

   Games: File 1 only.
   Versions: Japanese. */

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

extern RoomExtraSlot gRoomObjects[32];

RoomExtraSlot *Grid_FindById(s8 id);
void Grid_MakeActor(RoomExtraSlot *o);

extern FootprintOffsets D_006E5880;     /* the eight points around an actor that count as its footprint (x, z) */
extern u32 D_00710C00[][3];             /* the grid's squares taken this frame: 96 rows of 96 bits, one per square */
extern u32 D_00711080[96][3];           /* the grid's squares the room itself takes (walls, fixed furniture) */
extern f32 D_00395EA4[];                /* the height of the grid's floor, in game units */
/* gNpcPool, gEnemyPool: the NPC and enemy records, read here only for their front part (Occupant) */
extern u8 gNpcPool[10][0x1170];
extern u8 gEnemyPool[50][0xD90];

/* Marks the grid squares under one character's footprint (eight points round it), when it stands on the grid's floor
   level (less than 50 game units above it). Written as a macro because the original repeats the code for each list
   of characters. match: it uses the caller's offsets, k, cell, probe, pz and row. */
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

/* Puts room object id back in the room: marks it placed (flag 1); when it is in the player's room and has no model
   yet, makes one; then rebuilds the room's walls so characters bump into it. Called by room scripts.
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_EnableById(s8 id) {
    RoomExtraSlot *o;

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

/* Rebuilds which grid squares are taken: first the room's own (D_00711080), then every square a player, NPC or enemy
   stands on. Grid_ClassifyPush runs it each time it checks a push, so a box is not pushed onto someone.
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_RebuildOccupancy(void) {
    FootprintOffsets offsets = D_006E5880;
    s32 i;
    s32 k;
    s32 cell[2];
    f32 probe[3];
    f32 *pz;
    s32 *row;

    memcpy(D_00710C00, D_00711080, 0x480); /* 96 rows x 12 bytes */
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: pointers to probe z and
       the cell column, set with the first loop's counter */
    /* the 8 players, the 10 NPCs and the 50 enemies */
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

/* A second player asks to help push room object id from the side it faces (angle: its facing, 0x10000 a full turn).
   Only in the session modes that allow it (is_session_submode_1_or_2), and only while the object is free of flags
   0x10 and 0x20. Out: 1 when this player holds the claim on that side (it took it, or already had it), else 0.
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
s8 Grid_ClaimSecondaryDirection(u8 id, u16 angle) {
    RoomExtraSlot *o;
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
    /* the side faced, rounded to a quarter turn, as one bit; only a side the object can be pushed from */
    m = (1 << (((s32)angle + 0x2000) / 0x4000 & 3)) & o->sides;
    if (m != 0) {
        if (o->helperSide == 0) { /* no claim yet: take it */
            o->helperSide = m;
            r = 1;
        }
        if (o->helperSide == m) {
            r = 1;
        }
    }
    return r;
}

/* Counts one more frame of a player pushing room object id from the side it faces (angle, 0x10000 a full turn). The
   first frame fixes the push direction; pushes from another side do not count. Runs every frame a player pushes.
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_CountPush(u8 id, u16 angle) {
    RoomExtraSlot *o;
    u8 m;

    o = &gRoomObjects[id & 0x1F];
    if (o == NULL || o->used == 0) {
        return;
    }
    m = (1 << (((s32)angle + 0x2000) / 0x4000 & 3)) & o->sides;
    if (o->move == 0) {
        o->move = m; /* first frame: this side is the push direction */
    }
    if (o->move == m) {
        o->push++; /* one more frame of pushing */
    }
}

/* Lets go of the second player's claim on room object slot (see Grid_ClaimSecondaryDirection).
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_ClearSecondaryClaim(u8 slot) {
    RoomExtraSlot *s = &gRoomObjects[slot & 0x1F];

    if (s->used != 0) {
        s->helperSide = 0;
    }
}

/* Takes one frame off room object id's push count; a push step runs it as the player's push ends. When the count
   reaches 0, or the object has finished moving (flag 2), the push is over: flag 2 and the push direction are cleared.
   Name: from a community label (not checked against the game).
   Games: File 1 only.
   Versions: Japanese. */
void Grid_DecayPush(u8 id) {
    RoomExtraSlot *o;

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

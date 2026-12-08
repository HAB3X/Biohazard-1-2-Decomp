/* GAME.BIN: actor state starts and ticks (both games). */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "gamedecl.h"

/* The parts of an actor that the approach to its spawn row touches. */
typedef struct {
    u8 pad0[0xA];
    u8 step;      /* 0x0A */
    u8 padB[5];
    s16 timer;    /* 0x10 */
    u8 pad12[0x32 - 0x12];
    u8 unk32;     /* 0x32 */
    u8 pad33[0x38 - 0x33];
    f32 pos[3];   /* 0x38 */
    u8 pad44[0x92 - 0x44];
    u16 yaw;      /* 0x92 */
    u8 pad94[0xCC - 0x94];
    f32 speedX;   /* 0xCC */
    u8 padD0[0xD4 - 0xD0];
    f32 speedZ;   /* 0xD4 */
    u8 padD8[VER(0xB98, 0xBB0) - 0xD8];
    u8 spawnRow;  /* 0xB98 */
    u8 padB99[VER(0xBAF, 0xBC7) - VER(0xB99, 0xBB1)];
    u8 eventFlag; /* 0xBAF */
} SpawnApproachView;

/* A row of the spawn table (0x60 bytes): the x position at 0x00 and the z position at 0x08, read as separate tables. */
typedef struct {
    s32 v;
    u8 pad[0x5C];
} SpawnCoord;

extern u8 D_0023BF7C;
extern u32 D_0048AD90[];
extern Vec3 D_006E5548;
extern SpawnCoord D_0071A040[];
extern SpawnCoord D_0071A048[];
void EvFlag_PutAsOurs(s32 id, s32 on);
void func_00678E60(Thing *t, s32 motion, s8 mode);

/* Starts an actor's approach to its spawn row: arms a six second timer, raises its event flag if it is still down and
   sets the speeds that bring it to the row's position, shifted by a fixed offset turned to its heading, in 16 steps. */
void start_spawn_row_approach(Thing *t) {
    SpawnApproachView *a = (SpawnApproachView *)t;
    Vec3 offset;
    s32 id;
    s32 bit;
    u32 word;
    f32 dx;
    f32 dz;

    a->unk32 = 0xFF;
    a->step++;
    a->timer = 0x168 / D_0023BF7C;
    id = a->eventFlag;
    bit = 1 << (id & 0x1F);
    word = D_0048AD90[id >> 5];
    if (!(word & bit)) {
        EvFlag_PutAsOurs(id, 1);
    }
    offset = D_006E5548;
    flvecRotY(&offset.x, D_00239E18 * (s32)a->yaw / 65536.0f);
    dx = offset.x + D_0071A040[a->spawnRow].v;
    dz = offset.z + D_0071A048[a->spawnRow].v;
    dx -= a->pos[0];
    dz -= a->pos[2];
    a->speedX = dx / 16.0f;
    a->speedZ = dz / 16.0f;
    func_00678E60(t, VER(0x6A, 0x39), 0);
}

/* The parts of an actor that the cell counter touches. */
typedef struct {
    u8 pad0[0x16C];
    u8 tracksCell;  /* 0x16C: the actor's time in one cell is being counted */
    u8 pad16D[VER(0xD54, 0xD6C) - 0x16D];
    s16 cellFrames; /* 0xD54 */
} CellCounterView;

/* Counts the frames the actor stays inside one 8 by 8 cell of the room grid: the count restarts at 0 when it is not
   tracked or when it steps into another cell, and the result is kept to 15 bits. */
s16 count_frames_in_same_cell(Thing *t) {
    CellCounterView *c = (CellCounterView *)t;
    s32 x, prevX, z, prevZ;

    if (c->tracksCell == 0) {
        return c->cellFrames = 0;
    }
    x = (s32)t->pos[0];
    prevX = (s32)t->prevPos[0];
    z = (s32)t->pos[2];
    prevZ = (s32)t->prevPos[2];
    if ((x & ~7) != (prevX & ~7)) {
        return c->cellFrames = 0;
    }
    if ((z & ~7) != (prevZ & ~7)) {
        return c->cellFrames = 0;
    }
    c->cellFrames++;
    return c->cellFrames & 0x7FFF;
}

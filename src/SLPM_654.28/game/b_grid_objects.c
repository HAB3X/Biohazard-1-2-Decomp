/* GAME.BIN (File 1 only): the room's grid objects: capacity counter and request tests. */

#include "common.h"

/* One of the room's extra object slots (D_00395720[32], 0x3C bytes): the grid objects. */
typedef struct {
    s8 active;
    u8 unk1[3];
    u16 type;
    u8 unk6[0x12];
    s8 x;
    s8 y;
    u8 dirMask;
    s8 count;
    s8 request;
    u8 direction;
    s8 w;
    u8 unk20;
    s8 h;
    u8 unk22[2];
    s32 flags;
    u8 unk28[0x14];
} GridObject;

/* The room's grid: size and, from 0x490, one 96-bit row of taken cells per column (D_00395EA0). */
typedef struct {
    u8 pad0[0xC];
    s16 width;
    s16 height;
    u8 pad10[0x490 - 0x10];
    u32 taken[96][3];
} GridDef;

/* Per grid object type (8 bytes, D_00716000). */
typedef struct {
    u8 unk0;
    s8 capacity;
    s8 threshold;
    u8 unk3;
    s8 param4;
    u8 param5;
    u8 unk6[2];
} GridType;

extern GridObject D_00395720[32];
extern GridType D_00716000[];
extern GridDef D_00395EA0;
s8 RoomObj_AtCell(s8 x, s8 y);

/* Adds one to a room grid object's count while it is below its type's capacity. */
void increment_room_grid_object_capacity(u8 id) {
    GridObject *g = &D_00395720[id & 0x1F];

    if (g->active != 0 && g->count < D_00716000[g->type].capacity) {
        g->count++;
    }
}

/* Takes one off a room grid object's count while it is above zero. */
void decrement_room_grid_object_capacity(u8 id) {
    GridObject *g = &D_00395720[id & 0x1F];

    if (g->active != 0 && g->count > 0) {
        g->count--;
    }
}

/* Tells whether a room grid object is active, not changing and below its type's capacity. */
s32 test_room_grid_object_counter_below_capacity_and_not_transitioning_candidate(u8 id) {
    GridObject *g = &D_00395720[id & 0x1F];

    if (g->active == 0) {
        return 0;
    }
    if (g->flags & 2) {
        return 0;
    }
    return g->count < D_00716000[g->type].capacity;
}

/* Whether the grid object in slot id can move one cell towards dir (1 +y, 2 +x, 4 -y, 8 -x): the strip of mask
   cells it would enter is free and no other object takes the matching real cells. */
s32 test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(s32 id, s32 dir);
#ifdef NON_MATCHING   /* same behaviour, 272 against 256 instructions: the early returns put the epilogue load in the branch delay slot, the slot address and id mask use other registers */
s32 test_room_grid_object_direction_against_padded_static_mask_and_cell_owners_candidate(s32 id, s32 dir) {
    GridObject *s = &D_00395720[(u8)id & 0x1F];
    s8 px;
    s8 py;
    s8 edge;
    s8 c;
    s32 n;

    if (s == 0 || s->active == 0) {
        return 0;
    }
    if (s->x < 0 || s->x >= D_00395EA0.width) {
        return 0;
    }
    if (s->y < 0 || s->y >= D_00395EA0.height) {
        return 0;
    }
    px = s->x + 1;
    py = s->y + 1;
    switch ((u8)dir) {
    case 2:
        edge = px + s->w;
        c = py;
        for (n = 0; n < s->h; n++, c++) {
            if (D_00395EA0.taken[edge][c >> 5] & (1 << (c & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(edge - 1, c - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 1:
        edge = py + s->h;
        c = px;
        for (n = 0; n < s->w; n++, c++) {
            if (D_00395EA0.taken[c][edge >> 5] & (1 << (edge & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(c - 1, edge - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 8:
        edge = px - 1;
        c = py;
        for (n = 0; n < s->h; n++, c++) {
            if (D_00395EA0.taken[edge][c >> 5] & (1 << (c & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(edge - 1, c - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    case 4:
        edge = py - 1;
        c = px;
        for (n = 0; n < s->w; n++, c++) {
            if (D_00395EA0.taken[c][edge >> 5] & (1 << (edge & 0x1F))) {
                return 0;
            }
            if (RoomObj_AtCell(c - 1, edge - 1) >= 0) {
                return 0;
            }
        }
        return 1;
    default:
        return 0;
    }
}
#endif

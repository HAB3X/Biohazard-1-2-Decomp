/* GAME.BIN (File 1 only): the room's grid objects: capacity counter and request tests. */

#include "common.h"

/* One of the room's extra object slots (D_00395720[32], 0x3C bytes): the grid objects. */
typedef struct {
    s8 active;
    u8 unk1[3];
    u16 type;
    u8 unk6[0x14];
    u8 dirMask;
    s8 count;
    s8 request;
    u8 direction;
    u8 unk1E[6];
    s32 flags;
    u8 unk28[0x14];
} GridObject;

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

/* GAME.BIN (File 1 only): grid object type reads and the saved actor records */

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[4];
    u16 type;
    u8 pad6[0x36];
} GridSlot;

typedef struct {
    s8 b0;
    s8 b1;
    s8 b2;
    s8 b3;
    s8 b4;
    u8 b5;
    u8 pad[2];
} GridType;

extern GridSlot D_00395720[];
extern u16 D_00395E68[];
extern GridType D_00716000[];

typedef struct {
    u8 pad0;
    s8 room;
    u8 pad2[6];
    Vec3 pos;
    s16 yaw;
    u8 pad16[0x28 - 0x16];
    s32 phase;
    u8 pad2C[0x78 - 0x2C];
} SavedRec;

extern SavedRec D_003614F0[];

/* Returns the request threshold of a room grid object's type. */
s8 get_room_grid_object_type_primary_request_threshold_candidate(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = D_00395720[id].type;
    } else {
        type = D_00395E68[0];
    }
    return D_00716000[type].b2;
}

/* Returns the fourth parameter of a room grid object's type. */
s8 get_room_grid_object_type_signed_parameter4_candidate(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = D_00395720[id].type;
    } else {
        type = D_00395E68[0];
    }
    return D_00716000[type].b4;
}

/* Returns the fifth parameter of a room grid object's type. */
u8 get_room_grid_object_type_param5(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = D_00395720[id].type;
    } else {
        type = D_00395E68[0];
    }
    return D_00716000[type].b5;
}

/* Saves the actor's position, facing, room and phase into its slot of the saved record table. */
void save_actor_6d6de0_transform(Thing *t) {
    SavedRec *r = &D_003614F0[FIELD(t, u8, 0xFB5)];

    r->pos = *(Vec3 *)&t->pos[0];
    r->yaw = t->rot[1];
    r->room = t->scenario;
    r->phase = FIELD(t, s32, 0x1150);
}

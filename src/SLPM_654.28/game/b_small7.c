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

s8 get_room_grid_object_type_primary_request_threshold_candidate(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = D_00395720[id].type;
    } else {
        type = D_00395E68[0];
    }
    return D_00716000[type].b2;
}

s8 get_room_grid_object_type_signed_parameter4_candidate(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = D_00395720[id].type;
    } else {
        type = D_00395E68[0];
    }
    return D_00716000[type].b4;
}

u8 get_room_grid_object_type_unsigned_parameter5_candidate(u8 id) {
    u16 type;

    if (id < 0x20) {
        type = D_00395720[id].type;
    } else {
        type = D_00395E68[0];
    }
    return D_00716000[type].b5;
}

void save_actor_6d6de0_transform_and_sequence_to_record_candidate_00690620(Thing *t) {
    SavedRec *r = &D_003614F0[FIELD(t, u8, 0xFB5)];

    r->pos = *(Vec3 *)&t->pos[0];
    r->yaw = FIELD(t, s16, 0x92);
    r->room = FIELD(t, u16, 0x1E2);
    r->phase = FIELD(t, s32, 0x1150);
}

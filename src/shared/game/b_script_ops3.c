/* GAME.BIN: script ops that remove model placements, object pairs and create linked tasks. */

#include "common.h"

/* D_003614F0's entries (0x78 bytes): the room's entity registry; the 0x4 halfword is the model. */
typedef struct {
    u8 unk0[4];
    u16 model;
    u8 unk6[0x72];
} RoomEntity;

/* A pair of halfwords of D_0048A010 (0xFFFF: free). */
typedef struct {
    u16 id;
    u16 other;
} ObjectPair;

/* The linked task record the script ops fill (0x2C bytes at least). */
typedef struct {
    u8 used;
    u8 unk1;
    u8 type;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6[0xE];
    void *callback;
    u8 unk18[4];
    u8 unk1C[0xC];
    s32 unk28;
} LinkedTask;

extern u8 D_0048BE80[];
extern RoomEntity D_003614F0[];
extern ObjectPair D_0048A010[0x80][4];

s32 Npc_UnplaceModel(u32 model);
void unregister_first_room_entity_matching(u8 type, s32 id);
void *resolve_scenario_callback_pointer(u8 id);
LinkedTask *func_00543600(s32 last);

s32 script_op_object_release_and_notify(u32 *args) {
    u32 model = args[0];
    RoomEntity *e;
    s32 i;

    if (model >= 0xC8) {
        model = D_0048BE80[model] + 0xC8;
    }
    Npc_UnplaceModel(model);
    for (i = 0, e = D_003614F0; i < 0x40; i++, e++) {
        if (e->model == model) {
            unregister_first_room_entity_matching(1, i);
            break;
        }
    }
    return 0;
}

s32 script_op_remove_object_pairs_all_rows(u32 *args) {
    u16 id = args[0];
    s32 i;
    s32 j;

    for (i = 0; i < 0x80; i++) {
        for (j = 0; j < 4; j++) {
            if (D_0048A010[i][j].id == id) {
                D_0048A010[i][j].id = 0xFFFF;
                D_0048A010[i][j].other = 0xFFFF;
            }
        }
    }
    return 0;
}

/* Script command: creates a type 5 linked task with the scenario's callback for the given id; returns 0. */
s32 script_op_create_linked_task_type_five(u32 *args) {
    void *cb;
    u8 id = args[0];
    LinkedTask *t;

    if ((cb = resolve_scenario_callback_pointer(id)) == NULL) {
        return 0;
    }
    t = func_00543600(1);
    if (t == NULL) {
        return 0;
    }
    t->used = 1;
    t->type = 5;
    *(s32 *)&t->unk18 = 0;
    t->unk3 = id;
    t->unk28 = 0;
    t->unk4 = args[1];
    t->unk5 = args[2];
    t->callback = cb;
    return 0;
}

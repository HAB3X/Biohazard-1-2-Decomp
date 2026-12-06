/* GAME.BIN: script ops and small UI tests: the object model table, callback tasks, the inventory modal state and the aux actor slots. */

#include "common.h"
#include "gamedecl.h"
#include "enemy.h"
#include "thing.h"

extern u8 D_0023BDF8[4];
extern u8 D_0048BE80[];
extern u8 D_00720BE1[];
extern u8 D_00720BE2[];
extern u8 D_00720BE5[];
extern u8 D_00389744[];

void *memcpy(void *dst, const void *src, u32 n);
void *create_callback_task(void *owner, void *fn);
void func_005A7F90(void);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z);

void copy_entire_room_entity_registry_state_to_or_from_caller(void *buf, s8 fromCaller) {
    if (fromCaller == 0) {
        memcpy(buf, D_0070F8B0, 0x848);
    } else {
        memcpy(D_0070F8B0, buf, 0x848);
    }
}

u8 claim_first_of_four_auxiliary_actor_attachment_slots(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (D_0023BDF8[i] == 0) {
            D_0023BDF8[i] = 1;
            return i;
        }
    }
    return 0xFF;
}

s32 func_00656040(Thing *t) {
    if ((u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        return 1;
    }
    return 0;
}

s32 script_op_object_create_default_adapter_candidate(u32 *args) {
    u32 model = args[0];

    if (model >= 0xC8) {
        model = D_0048BE80[model] + 0xC8;
    }
    Npc_PlaceModel(model, 0, 0, 0);
    return 0;
}

s32 script_op_create_callback_task_5d8850(u32 *args) {
    u8 *task = create_callback_task(NULL, func_005A7F90);

    if (task != NULL) {
        task[3] = args[0];
    }
    return 0;
}

s32 test_inventory_primary_modal_action_sixteen_candidate(void) {
    if (D_00720BE1[0] != 1) {
        return 0;
    }
    if (D_00720BE2[0] != 1) {
        return 0;
    }
    if (D_00389744[0] != 1) {
        return 0;
    }
    return D_00720BE5[0] == 0x10;
}

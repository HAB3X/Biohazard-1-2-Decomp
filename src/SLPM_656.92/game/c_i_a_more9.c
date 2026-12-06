#include "common.h"
#include "object.h"
#include "game.h"
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
void Char_SaveStart(DrawObjFull *o);
s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
extern u8 D_0048BF7E[];
s32 is_locally_controlled_actor_candidate(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_f680(DrawObjFull *o);

s32 preempt_actor_category_zero_control_chain_or_select_secondary_de_candidate(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (is_locally_controlled_actor_candidate(o) == 1 && D_0048BF7E[0] == o->kind + 1) {
        return 0;
    }
    if (actor_primary_transition_disabled_zero_stub_f680(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (FIELD(o, u32, 0xF90) & 2) {
        o->act[0] = 1;
        o->act[1] = 0xDE;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    return 0;
}

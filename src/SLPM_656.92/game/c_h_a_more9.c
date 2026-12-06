#include "common.h"
#include "object.h"
#include "game.h"

s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
void Char_SaveStart(DrawObjFull *o);
s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 dir);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir);
s32 preempt_actor_control_chain_or_select_secondary74_or77_by_f80_bit1_candidate(DrawObjFull *o);
s32 preempt_actor_control_chain_or_select_secondary74_when_f80_maskc_clear_candidate(DrawObjFull *o);

s32 preempt_actor_control_chain_or_select_secondary74_or77_by_f80_bit1_candidate(DrawObjFull *o) {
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
    /* match: the first read of the flags is by integer address, so the later read doesn't share its address register */
    if (!(*(u32 *)((s32)o + 0xF90) & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 2)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 2)) {
        return 1;
    }
    if (FIELD(o, u32, 0xF90) & 1) {
        o->act[0] = 1;
        o->act[1] = 0x77;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 preempt_actor_control_chain_or_select_secondary74_when_f80_maskc_clear_candidate(DrawObjFull *o) {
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
    if (o->type == 0 && Char_CheckWalk(o, 2)) {
        return 1;
    }
    if (o->type == 0 && transition_directional_substate_from_f78_edge_bits_candidate(o, 2)) {
        return 1;
    }
    if (!(FIELD(o, u32, 0xF90) & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

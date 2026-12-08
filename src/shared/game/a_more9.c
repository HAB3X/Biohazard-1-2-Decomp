/* GAME.BIN: the control priority chains of the character's action states: each state asks its checks in turn (enter the interaction, obstacle, zone, aim, turn, run, walk) and takes the first that fires; the last case enters the idle states 0x4A/0x53/0x74/0x77. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"

s32 enter_substate_b7_from_flag80_and_f78_bit20(DrawObjFull *o);
s32 Char_CheckConditionChange(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_e950(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckAim(DrawObjFull *o);
s32 Char_CheckQuickTurn(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 leave_motion2004_family_by_input_and_surface_candidate(DrawObjFull *o);
s32 leave_motion2004_family_with_animation_admission_candidate(DrawObjFull *o);
s32 resume_substate0c_phase_one_from_f80_bit1(DrawObjFull *o);
s32 resume_substate09_phase_one_from_f80_bit2(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);

s32 actor_action_one_primary_state0c_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && leave_motion2004_family_by_input_and_surface_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

s32 actor_action_one_primary_state09_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && leave_motion2004_family_with_animation_admission_candidate(o)) {
        return 1;
    }
    return 0;
}

s32 actor_action_one_primary_states_0d_0e_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_e950(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && leave_motion2004_family_by_input_and_surface_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && resume_substate0c_phase_one_from_f80_bit1(o)) {
        return 1;
    }
    return 0;
}

s32 actor_action_one_primary_states_0a_0b_priorities(DrawObjFull *o) {
    if (o->type == 0 && enter_substate_b7_from_flag80_and_f78_bit20(o)) {
        return 1;
    }
    if (Char_CheckConditionChange(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && leave_motion2004_family_with_animation_admission_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    if (o->type == 0 && resume_substate09_phase_one_from_f80_bit2(o)) {
        return 1;
    }
    return 0;
}

s32 prioritize_short_control_chain_with_state5a_edge_and_bit2_release_candidate(DrawObjFull *o) {
    u32 f;

    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    f = FIELD(o, u32, 0xF78);
    if (f & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if ((f & 0x10) && (FIELD(o, u32, 0xF80) & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x5A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (!(FIELD(o, u32, 0xF80) & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 dir);
s32 gate_control_request_consumption_by_local_input_candidate(DrawObjFull *o);
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir);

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
    if (!(FIELD(o, u32, VER(0xF80, 0xF90)) & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x74;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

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
    if (!(*(u32 *)((s32)o + VER(0xF80, 0xF90)) & 1)) {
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
    if (FIELD(o, u32, VER(0xF80, 0xF90)) & 1) {
        o->act[0] = 1;
        o->act[1] = 0x77;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 prioritize_short_control_chain_then_enter_state53_on_bit2_hold_candidate(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (FIELD(o, u32, 0xF78) & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    /* match: the first read of the flags is by integer address, so the later read doesn't share its address register */
    if (!(*(u32 *)((s32)o + 0xF80) & 2)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (FIELD(o, u32, 0xF80) & 2) {
        o->act[0] = 1;
        o->act[1] = 0x53;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 Char_CheckRun(DrawObjFull *o, u8 set);
s32 Char_CheckBackAway(DrawObjFull *o, u8 set);

s32 prioritize_actor_controls_then_return_idle_when_f80_direction_pair_clear_candidate(DrawObjFull *o) {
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
    if (FIELD(o, u32, 0xF78) & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && transition_directional_substate_from_f78_edge_bits_candidate(o, 1)) {
        return 1;
    }
    if (!(FIELD(o, u32, 0xF80) & 0xC)) {
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 prioritize_actor_controls_then_idle_on_f80_bit1_release_candidate(DrawObjFull *o) {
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
    if (FIELD(o, u32, 0xF78) & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (!(FIELD(o, u32, 0xF80) & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 1)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 prioritize_actor_controls_then_enter_state4d_phase0_on_single_hold_candidate(DrawObjFull *o) {
    u32 f;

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
    if (FIELD(o, u32, 0xF78) & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    f = FIELD(o, u32, 0xF80);
    if (!(f & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 1)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    } else if (!(f & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 prioritize_actor_controls_then_enter_state4d_phase1_on_f80_hold_candidate(DrawObjFull *o) {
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
    if (FIELD(o, u32, 0xF78) & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 1)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    if (!(*(u32 *)((s32)o + 0xF80) & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 1)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (FIELD(o, u32, 0xF80) & 1) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 actor_primary_transition_disabled_zero_stub_fb70(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_fb80(DrawObjFull *o);
s32 actor_primary_transition_disabled_zero_stub_dcf0(DrawObjFull *o, u8 a);

s32 prioritize_actor_controls_then_escalate_combined_hold_to_state50_candidate(DrawObjFull *o) {
    u32 f;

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
    if (FIELD(o, u32, 0xF78) & 0x440) {
        o->act[0] = 1;
        o->act[1] = 0x59;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 1)) {
        return 1;
    }
    /* match: the first read of the flags is by integer address, so the later read doesn't share it and f isn't kept across the calls */
    f = *(u32 *)((s32)o + 0xF80);
    if (!(f & 1)) {
        if (transition_directional_substate_phase_one_for_flag2000(o, 1)) {
            return 1;
        }
        o->act[0] = 1;
        o->act[1] = 0x4A;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    } else if (!(f & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 0x4D;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 1)) {
        return 1;
    }
    if (FIELD(o, u32, 0xF80) & 1) {
        o->act[0] = 1;
        o->act[1] = 0x50;
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 actor_action_one_primary_state32_priorities(DrawObjFull *o) {
    if (o->type == 0 && Char_CheckObstacle(o)) {
        return 1;
    }
    if (o->type == 0 && gate_control_request_consumption_by_local_input_candidate(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckZonesAndIdle(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb70(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_fb80(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckAim(o)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckQuickTurn(o)) {
        return 1;
    }
    if (o->type == 0 && actor_primary_transition_disabled_zero_stub_dcf0(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckRun(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckWalk(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckBackAway(o, 0)) {
        return 1;
    }
    if (o->type == 0 && Char_CheckTurn(o, 0)) {
        return 1;
    }
    return 0;
}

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
    if (FIELD(o, u32, VER(0xF80, 0xF90)) & 2) {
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

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "gamedecl.h"
void switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(Thing *t, s32 motion);
s32 Thing_PickTarget(Thing *t, s32 a);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_60f710_state_transition_and_select_event_code_candidate(Thing *t, s32 act, s32 step);
void activate_actor_animation_track_banks(Thing *t);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
extern u8 D_0023BF7C;
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(Thing *t);
void select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(Thing *t);
void activate_actor_animation_track_banks(Thing *t);
s32 Thing_PickTarget(Thing *t, s32 a);
void tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(Thing *t, u8 *counter);
void turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(Thing *t, f32 *to, s32 limit);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
s16 func_00603420(s32 a);
s32 Thing_PickTarget(Thing *t, s32 a);
s16 S16_ClampAbs(s16 v, s16 limit);
extern u8 D_0023BF7C;
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(Thing *t, s32 motion, f32 start);
void choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(Thing *t);
void tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(Thing *t);
void transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(Thing *t, s32 act, s32 step);

void tick_actor_60f710_secondary_eight_backstep_toward_required_target_candidate(Thing *t);
void tick_actor_61c3e0_primary_one_secondary_eight_motion_completion_selection_candidate(Thing *t);
void tick_actor_60f710_primary_three_secondary_four_exact_completion_recovery_candidate(Thing *t);
void tick_actor_61c3e0_primary_one_secondary_four_target_bearing_alignment_candidate(Thing *t);
void tick_actor_61c3e0_primary_one_secondary_zero_idle_loop_candidate(Thing *t);

void tick_actor_60f710_secondary_eight_backstep_toward_required_target_candidate(Thing *t) {
    Thing *tgt = t->target;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkE = func_00603420(0x16); /* match: the original passes a stray 0x16 in a0 */
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, 1);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        FIELD(t, u8, 0xC9E) = 1;
        t->pos[0] -= 5.0f * func_003400C0(t->rot[1]);
        t->pos[2] -= 5.0f * func_00340100(t->rot[1]);
        turn_actor_60f710_toward_position_by_signed_halfword_limit_candidate(t, tgt->pos, 0x600);
        tick_actor_animation_tracks_candidate(t, 1.0f);
        tick_signed_byte_counter_and_emit_actor_node_effect69_candidate(t, (u8 *)t + 0xC56);
        break;
    }
}

void tick_actor_61c3e0_primary_one_secondary_eight_motion_completion_selection_candidate(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (FIELD(t, u8, 0xBBB)) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 1, 0.0f);
            break;
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            choose_actor_61c3e0_descriptor_action_with_near_bearing_interposition_candidate(t);
        }
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

void tick_actor_60f710_primary_three_secondary_four_exact_completion_recovery_candidate(Thing *t) {
    FIELD(t, s32, 0xCB0) |= 0x201;
    FIELD(t, s16, 0x546) = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch_actor_60f710_motion_with_primary_scaled_blend_or_tick_candidate_005F0C30(t, FIELD(t, u8, 0xB37) ? 0xD : 0xC);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            if (t->hp <= 0) {
                if (FIELD(t, u8, 0xBBB) == 1) {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 2);
                } else {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 0);
                }
            } else {
                if (FIELD(t, u8, 0xBBB) == 1) {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 3);
                } else {
                    save_actor_60f710_state_transition_and_select_event_code_candidate(t, 4, 1);
                }
            }
        }
        break;
    }
}

void tick_actor_61c3e0_primary_one_secondary_four_target_bearing_alignment_candidate(Thing *t) {
    s16 n;

    FIELD(t, u8, 0xC9E) = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        if (FIELD(t, s16, 0xBF4) < 0) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0xD, 0.0f);
        } else {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0xC, 0.0f);
        }
        FIELD(t, s16, 0x9A) = D_0023BF7C * 585;
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        n = t->unkE - 1;
        t->unkE = n;
        if (n < 0 || (FIELD(t, s16, 0xBF4) < 0x800 && FIELD(t, s16, 0xBF4) > -0x800)) {
            transition_actor_61c3e0_state_save_previous_and_reseed_timer_candidate_005FC950(t, 1, t->act[3]);
        } else {
            t->rot[1] += S16_ClampAbs(FIELD(t, s16, 0xBF4), FIELD(t, s16, 0x9A));
        }
        tick_actor_animation_tracks_candidate(t, 1.0f);
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

void tick_actor_61c3e0_primary_one_secondary_zero_idle_loop_candidate(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        switch (FIELD(t, u8, 0xBBB)) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005FEA40(t, 1, 0.0f);
            break;
        }
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
            n = t->unkE - 1;
            t->unkE = n;
            if (n <= 0) {
                select_actor_61c3e0_primary_one_idle_variant_and_reseed_candidate(t);
            }
        } else if (Thing_PickTarget(t, 0xFA)) {
            select_actor_61c3e0_descriptor_action_with_narrow_bearing_alignment_candidate(t);
        }
        break;
    case 0xA:
    case 0xB:
        tick_actor_61c3e0_intermediate_motion15_16_17_phases_candidate(t);
        break;
    }
}

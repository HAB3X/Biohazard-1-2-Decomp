/* GAME.BIN (File 1 only) */

#include "common.h"
#include "ver.h"
#include "thing.h"

void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

extern void (*D_006E4AB0[])(Thing *t);
extern void (*D_006FD0E0[])(Thing *t);
extern void (*D_006E54F0[])(Thing *t);
void func_006782F0(Thing *t);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
s32 Thing_PickTarget(Thing *t, s32 range);
s32 Thing_TakeCandidateTarget(Thing *t);
void request_spatial_actor_sound_in_bank_twelve_candidate(Thing *t, s32 sound, s32 a);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(Thing *t, s32 a);
void tick_actor_scenario_1c_repeated_numeric_motion_request_until_flag_candidate(Thing *t);

void tick_actor_6ed9c0_auxiliary_sequence_only_in_scenario_1c_candidate(Thing *t) {
    switch (*(u16 *)0x3065AA) {
    case 0x1C:
        tick_actor_scenario_1c_repeated_numeric_motion_request_until_flag_candidate(t);
        break;
    }
}

void conditionally_enter_actor_primary_three_substate_two_candidate(Thing *t, s32 flag) {
    switch ((u8)flag) {
    case 0:
        t->act[0] = 3;
        t->act[1] = 2;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006782F0(t);
        break;
    }
}

void dispatch_paired_action_secondary_state_when_target_exists_or_state_b(Thing *t) {
    void *target;
    s32 state;

    state = t->act[1];
    target = t->target;
    if (state == 0xB || target != NULL) {
        D_006E4AB0[(u8)state](t);
    }
}

void dispatch_actor_6cf0c0_primary_one_alignment_route_candidate_0069D0F0(Thing *t) {
    func_00604750(t, FIELD(t, f32, 0xBCC), FIELD(t, s32, 0xC8C), FIELD(t, f32, 0xBD0), 3);
    if (t->act[1] >= 3 && t->act[1] < 7) {
        Thing_PickTarget(t, 0xFA);
    }
    D_006FD0E0[t->act[1]](t);
}

void tick_motion_47_then_authority_route_or_related_target_action_two_two(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (FIELD(t, u8, 0xB1E) == 1 && Thing_TakeCandidateTarget(t) != 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 2);
        request_spatial_actor_sound_in_bank_twelve_candidate(t, 0xE, 0);
    }
}

void finish_roster_paired_transition_with_partner_signal_two_and_pending_state_11(Thing *t) {
    Thing *p;

    p = t->target;
    FIELD(t, s8, 0xC82) = 0;
    t->unk32 = 0xFF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        FIELD(p, s8, 0xB1E) = 2;
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 5, 0x11);
        FIELD(t, s8, 0xC2B) = 0x11;
        conditionally_encode_actor_action_and_flush_changed_record_candidate(t, 0x32);
    }
}

extern f32 D_00239E78;
extern void (*D_006E5580[])(Thing *t);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void step_actor_five_units_toward_horizontal_goal_unless_within_float_threshold(Thing *t, f32 *goal, f32 threshold);

void force_control_override_play_motion_1b_and_route_authority_after_completion(Thing *t) {
    u8 step;

    FIELD(t, s8, 0xC82) = 1;
    step = t->act[2];
    switch (step) {
    case 0:
        t->act[2] = step + 1;
        FIELD(t, u8, 0x115) |= 1;
        func_00678E60(t, 0x1B, 0);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
        break;
    }
}

void tick_motion_57_then_select_motion_58_and_continue_paired_approach(Thing *t) {
    Thing *p;

    p = t->target;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 1;
        func_00678E60(t, 0x58, 0);
        activate_actor_animation_track_banks(t);
    }
    if (p == NULL) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(FIELD(p, s32, 0xBA0) & 0x20000000)) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    step_actor_five_units_toward_horizontal_goal_unless_within_float_threshold(t, (f32 *)((u8 *)t + 0xC44), 10.0f);
}

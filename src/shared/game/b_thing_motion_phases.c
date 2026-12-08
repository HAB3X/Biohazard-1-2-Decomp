/* GAME.BIN: actor motion phases: play a motion, tick its tracks, then advance, turn or enter the requested state. */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_00386310[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void rotate_local_forty_unit_x_offset_by_interaction_yaw_into_actor_cc_vector(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);

void tick_continuous_route_walk_goal_turn_and_animation(Thing *t) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, VER(0xB9D, 0xBB5)));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), FIELD(t, s16, VER(0xBDA, 0xBF6)));
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

void tick_restored_pose_wait_timer_then_admit_close_target_state(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->unkE = 0;
        if ((FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) && t->target != NULL && FIELD(t, f32, VER(0xBD4, 0xBEC)) <= 230.0f) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 7);
        }
    }
}

void tick_motion_33_cycles_until_expiry_or_flag_recheck(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, VER(0xC86, 0xCA2)));
    }
}

void wait_motion_33_nonpositive_recheck_timer_and_continue_animation(Thing *t) {
    if (--FIELD(t, s16, 0xC) <= 0) {
        if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

void initialize_idle_clip_then_enter_action_two_six_on_target_flag(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        FIELD(t, u8, VER(0xC37, 0xC55)) = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 6);
        }
        break;
    }
}

void clear_falling_flag_and_tick_recovery_to_state_four_three(Thing *t) {
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 0;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
    }
}

void play_motion_52_clear_owner_binding_and_return_to_state_one_zero(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, VER(0xBA3, 0xBBB)) = 1;
        func_00678E60(t, VER(0x52, 0x2E), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}

void play_motion_38_in_pose_mode_zero_and_return_to_state_one_zero(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, VER(0xBA3, 0xBBB)) = 0;
        func_00678E60(t, VER(0x38, 0x16), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}

void finish_motion_59_into_next_phase_and_motion_zero(Thing *t) {
    t->unk54A = 5;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        func_00678E60(t, 0, 0);
    }
}

void advance_actor_animation_and_wait_counter_then_enter_primary_one_one_candidate(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 1);
    }
}

void enter_actor_interaction_motion58_and_reset_periodic_record_counter_candidate(Thing *t) {
    FIELD(t, u8, VER(0xC82, 0xC9E)) = 1;
    t->act[2]++;
    FIELD(t, u8, 0x115) &= 0xFE;
    func_00678E60(t, VER(0x58, 0x33), 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, s16, 0x10) = 0x3C;
}

void turn_to_saved_target_yaw_by_step_800_then_advance_phase(Thing *t) {
    FIELD(t, u8, VER(0xC82, 0xC9E)) = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x10) - FIELD(t, s16, 0x92), 0x800) != 0) {
        t->act[2]++;
    }
}

void tick_motion_33_until_countdown_then_choose_authority_router(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        } else {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

void publish_action_request_then_directly_select_state_one_b_without_initializer(Thing *t) {
    t->unk54A = 5;
    FIELD(t, u8, VER(0xBA5, 0xBBD)) = 1;
    t->unk32 = 0xFF;
    FIELD(t, s32, VER(0xC94, 0xCB0)) |= 0x201;
    clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
    t->act[0] = 1;
    t->act[1] = 0xB;
    t->act[2] = 0;
    t->act[3] = 0;
}

void finish_motion_57_into_58_and_seed_rotated_interaction_goal_offset(Thing *t) {
    t->unk54A = 5;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 0xFE;
        func_00678E60(t, VER(0x58, 0x33), 0);
        activate_actor_animation_track_banks(t);
        rotate_local_forty_unit_x_offset_by_interaction_yaw_into_actor_cc_vector(t);
    }
}

void play_motion_3a_plus_variant_in_pose_mode_zero_then_return(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, VER(0xBA3, 0xBBB)) = 0;
        func_00678E60(t, FIELD(t, u8, VER(0xBB1, 0xBC9)) + VER(0x3A, 0x17), 0);
        D_00386310[t->set] = 0xFF;
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
        }
        break;
    }
}

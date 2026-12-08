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
void rotate_local_forty_unit_x_offset(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);

/* Heads for the current route goal, turns the actor toward it and steps its animation. */
void tick_continuous_route_walk_goal_turn(Thing *t) {
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, VER(0xB9D, 0xBB5)));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->unkBDA);
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Ticks the actor's animation and counts down its wait; at zero, moves it on when it has a target within 230
   units. */
void tick_restored_pose_wait_timer(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        t->unkE = 0;
        if ((t->unkC94 & 0x800) && t->target != NULL && t->unkBD4 <= 230.0f) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 7);
        }
    }
}

/* Ticks the actor's animation and counts down its wait at each loop, then moves it on when the wait runs out. */
void tick_motion_33_cycles_until_expiry(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
    }
}

/* Counts down the actor's wait and, when it ends, sends the actor to its authority state or back to the previous
   step. */
void wait_motion_33_nonpositive_recheck_timer(Thing *t) {
    if (--FIELD(t, s16, 0xC) <= 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Starts the actor's idle motion, then moves it to action 2, substate 6 once its flag is set. */
void initialize_idle_clip(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_00678E60(t, 0, 0);
        activate_actor_animation_track_banks(t);
        t->unkC37 = 0;
        break;
    case 1:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (t->unkC94 & 0x800) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 6);
        }
        break;
    }
}

/* Clears the falling flag and steps the animation; at its end enters the next state. */
void clear_falling_flag_and_tick_recovery(Thing *t) {
    t->unkBA5 = 0;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 3);
    }
}

/* Starts motion 0x52 (0x2E in File 2), clears the actor's owner mark, then returns it to action 1, substate 0 when
   the animation ends. */
void play_motion_52_clear_owner_binding(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 1;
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

/* Starts motion 0x38 (0x16 in File 2), clears the actor's owner mark, then returns it to action 1, substate 0 when
   the animation ends. */
void play_motion_38_in_pose_mode_zero(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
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

/* Steps the animation and, when it ends, moves to the next phase and starts motion 0. */
void finish_motion_59_into_next_phase(Thing *t) {
    t->unk54A = 5;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        func_00678E60(t, 0, 0);
    }
}

/* Steps the animation and, when a countdown ends, enters the next state. */
void advance_actor_animation_and_wait_counter(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 1);
    }
}

/* Moves to the next phase, clears the actor's stop bit and starts motion 0x58. */
void enter_actor_interaction_motion58(Thing *t) {
    t->unkC82 = 1;
    t->act[2]++;
    t->parts[33] &= 0xFE;
    func_00678E60(t, VER(0x58, 0x33), 0);
    activate_actor_animation_track_banks(t);
    FIELD(t, s16, 0x10) = 0x3C;
}

/* Turns the actor toward its saved facing in steps of 0x800 and, when it is there, moves to the next phase. */
void turn_to_saved_target_yaw_by_step_800(Thing *t) {
    t->unkC82 = 1;
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x10) - t->rot[1], 0x800) != 0) {
        t->act[2]++;
    }
}

/* Ticks the actor's animation and counts down its wait, then moves the actor on. */
void tick_motion_33_until_countdown(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        } else {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    }
}

/* Clears the actor's flags, publishes its action record and puts it in action 1, substate 0xB. */
void publish_action_request(Thing *t) {
    t->unk54A = 5;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
    t->act[0] = 1;
    t->act[1] = 0xB;
    t->act[2] = 0;
    t->act[3] = 0;
}

/* When the actor's animation ends, starts motion 0x58 (0x33 in File 2) and shifts the actor's offset. */
void finish_motion_57_into_58(Thing *t) {
    t->unk54A = 5;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_00678E60(t, VER(0x58, 0x33), 0);
        activate_actor_animation_track_banks(t);
        rotate_local_forty_unit_x_offset(t);
    }
}

/* Starts a motion chosen by the actor's variant, clears its owner mark, then returns it to action 1, substate 0
   when the animation ends. */
void play_motion_3a_plus_variant(Thing *t) {
    t->unk54A = 4;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->unkBA3 = 0;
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

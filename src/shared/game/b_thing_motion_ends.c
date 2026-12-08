/* GAME.BIN: actor motion waits and ends: the timer or animation tracks run out, then the state advances or the authority is routed. */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    f32 speed;
    u8 unk4[8];
} ThingSpeed;
extern ThingSpeed D_006F4DC0[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);

/* Ticks the actor's animation, counting down its wait at each loop, and moves it on when the wait ends. */
void func_00665910(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
    }
}

/* Counts down the actor's wait and, when it ends, sends the actor to its authority state or back to the previous
   step. */
void func_006659B0(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Turns the actor toward its route goal while its walking animation plays, then starts the next motion when it
   ends. */
void tick_route_walk_alternate_clip(Thing *t) {
    t->unkE--;
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, VER(0xB9D, 0xBB5)));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->unkBDA);
    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed) > 0) {
        t->act[2] = 1;
        func_00678E60(t, VER(5, 2), 0);
        activate_actor_animation_track_banks(t);
    }
}

/* Ticks the actor's animation and counts down its wait; when it ends, routes the actor on or goes back to the
   previous step. */
void tick_timed_motion_recheck_and_route(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--FIELD(t, s16, 0xC) <= 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
}

/* Ticks the actor's animation and, when its wait runs out, moves it to action 4, substate 4. */
void tick_motion_61_duration(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 4);
    } else if (t->unkC94 & 0x800) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
    }
}

/* Ticks the actor's animation and counts down its wait, then moves the actor to action 4, substate 4 or back to
   the previous step. */
void tick_motion_61_recheck(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--FIELD(t, s16, 0xC) < 0) {
        if (t->unkC94 & 0x800) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 4);
        } else {
            t->act[2] = 1;
        }
    }
}

/* Moves to the next phase, sets a speed of 3 and a three-step countdown and starts a motion. */
void enter_three_cycle_motion_five(Thing *t) {
    t->act[2]++;
    FIELD(t, f32, VER(0xC40, 0xC5C)) = 3.0f;
    t->unkE = 3;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

/* Turns the actor toward its probe heading and, when it is there, moves to the next phase and starts a motion. */
void turn_to_probe_heading(Thing *t) {
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x9A) - t->rot[1], 0x80) != 0) {
        t->act[2]++;
        func_00678E60(t, VER(0x57, 0x32), 0);
        activate_actor_animation_track_banks(t);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* When motion 0x57's animation ends, moves to the next phase, clears the actor's stop bit and starts motion 0x58. */
void advance_motion_57_to_58(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        t->parts[33] &= 0xFE;
        func_00678E60(t, VER(0x58, 0x33), 0);
        activate_actor_animation_track_banks(t);
    }
}

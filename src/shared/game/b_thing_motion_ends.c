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

void func_00665910(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
    } else if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, VER(0xC86, 0xCA2)));
    }
}

void func_006659B0(Thing *t) {
    if (--FIELD(t, s16, 0xC) < 0) {
        if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

void tick_route_walk_alternate_clip_until_positive_track_result(Thing *t) {
    t->unkE--;
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, VER(0xB9D, 0xBB5)));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), FIELD(t, s16, VER(0xBDA, 0xBF6)));
    if (tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, VER(0xBA1, 0xBB9))].speed) > 0) {
        t->act[2] = 1;
        func_00678E60(t, VER(5, 2), 0);
        activate_actor_animation_track_banks(t);
    }
}

void tick_timed_motion_recheck_and_route_on_nonpositive_timer(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--FIELD(t, s16, 0xC) <= 0) {
        if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
        } else {
            t->act[2] = 1;
        }
    }
}

void tick_motion_61_duration_then_state_four_four_or_recheck(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--t->unkE <= 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 4);
    } else if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, VER(0xC86, 0xCA2)));
    }
}

void tick_motion_61_recheck_then_state_four_four_or_phase_one(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (--FIELD(t, s16, 0xC) < 0) {
        if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 4, 4);
        } else {
            t->act[2] = 1;
        }
    }
}

void enter_three_cycle_motion_five_deceleration_phase(Thing *t) {
    t->act[2]++;
    FIELD(t, f32, VER(0xC40, 0xC5C)) = 3.0f;
    t->unkE = 3;
    func_00678E60(t, VER(5, 2), 0);
    activate_actor_animation_track_banks(t);
}

void turn_to_probe_heading_then_enter_motion_57(Thing *t) {
    if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x9A) - FIELD(t, s16, 0x92), 0x80) != 0) {
        t->act[2]++;
        func_00678E60(t, VER(0x57, 0x32), 0);
        activate_actor_animation_track_banks(t);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

void advance_motion_57_to_58_and_clear_actor_flag_115_bit_one(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        FIELD(t, u8, 0x115) &= 0xFE;
        func_00678E60(t, VER(0x58, 0x33), 0);
        activate_actor_animation_track_banks(t);
    }
}

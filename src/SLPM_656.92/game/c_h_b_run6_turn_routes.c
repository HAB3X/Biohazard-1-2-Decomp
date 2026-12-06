#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    f32 speed;
    f32 pad[2];
} ThingSpeed;
extern ThingSpeed D_006F4DC0[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(Thing *t, s32 restart, s8 group);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);
s16 sample_factor_scaled_actor_timer_from_eight_value_row_candidate(u8 row);
s16 S16_ClampAbs(s16 v, s16 lim);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
typedef struct {
    u8 pad0[0xA];
    u8 step;
} StepView;
typedef struct {
    u8 pad0[0xC];
    s16 timer;
} TimerView;
void face_target_or_enter_state_two_five_when_close_and_admitted(Thing *t);
void tick_timed_motion_until_expiry_or_close_target_recheck(Thing *t);
void tick_slow_turn_route_recheck_and_route_on_nonpositive_timer(Thing *t);
void show_motion_eight_then_hold_control_override_with_continuous_animation(Thing *t);

void face_target_or_enter_state_two_five_when_close_and_admitted(Thing *t) {
    Thing *target = FIELD(t, Thing *, 0x24);

    if (FIELD(t, f32, 0xBEC) < 150.0f && (FIELD(t, s32, 0xCB0) & 0x800) && target != NULL && FIELD(target, u8, 0x54B) != 0x90) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 5);
    } else {
        FIELD(t, s16, 0x92) += S16_ClampAbs(FIELD(t, s16, 0xBF4), FIELD(t, s16, 0xBF6));
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBB9)].speed);
}

void tick_timed_motion_until_expiry_or_close_target_recheck(Thing *t) {
    s16 n;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = FIELD(t, s16, 0xE) - 1;
    FIELD(t, s16, 0xE) = n;
    if (n <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        return;
    }
    if ((FIELD(t, s32, 0xCB0) & 0x800) && FIELD(t, s32, 0x24) != 0 && FIELD(t, f32, 0xBEC) <= 300.0f) {
        FIELD(t, u8, 0xA)++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(FIELD(t, u8, 0xCA2));
    }
}

void tick_slow_turn_route_recheck_and_route_on_nonpositive_timer(Thing *t) {
    TimerView *v = (TimerView *)t;
    s16 n;

    tick_actor_animation_tracks_candidate(t, D_006F4DC0[FIELD(t, u8, 0xBB9)].speed);
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, 0xBB5));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC60), 0x40);
    n = v->timer - 1;
    v->timer = n;
    if (n <= 0) {
        if (FIELD(t, s32, 0xCB0) & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
            return;
        }
        FIELD(t, s8, 0xA) = 1;
    }
}

void show_motion_eight_then_hold_control_override_with_continuous_animation(Thing *t) {
    StepView *v = (StepView *)t;

    FIELD(t, s16, 0x546) = 5;
    FIELD(t, s8, 0xBBD) = 1;
    FIELD(t, u8, 0x32) = 0xFF;
    FIELD(t, s32, 0xCB0) |= 0x201;
    FIELD(t, s32, 0xCB0) |= 8;
    switch (v->step) {
    case 0:
        v->step++;
        FIELD(t, s8, 1) = 1;
        func_00678E60(t, 3, 0);
        activate_actor_animation_track_banks(t);
        return;
    case 1:
        FIELD(t, s8, 0xC9E) = 1;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
}

/* GAME.BIN: motion override, slow turn routes, goal stepping */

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

/* Shows the actor, starts motion 8 and then holds it. */
void show_motion_eight(Thing *t) {
    StepView *v = (StepView *)t;

    FIELD(t, s16, VER(0x54A, 0x546)) = 5;
    FIELD(t, s8, VER(0xBA5, 0xBBD)) = 1;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    t->unkC94 |= 8;
    switch (v->step) {
    case 0:
        v->step++;
        t->visible = 1;
        func_00678E60(t, VER(8, 3), 0);
        activate_actor_animation_track_banks(t);
        return;
    case 1:
        FIELD(t, s8, VER(0xC82, 0xC9E)) = 1;
        tick_actor_animation_tracks_candidate(t, 1.0f);
        return;
    }
}

/* Ticks the actor's animation while turning it toward its route goal at a slow rate, then routes it on when its
   wait ends. */
void tick_slow_turn_route_recheck_and_route(Thing *t) {
    TimerView *v = (TimerView *)t;
    s16 n;

    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
    refresh_heading_selected_route_goal_on_initialize_or_arrival_candidate(t, 1, FIELD(t, s8, VER(0xB9D, 0xBB5)));
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
    n = v->timer - 1;
    v->timer = n;
    if (n <= 0) {
        if (t->unkC94 & 0x800) {
            route_actor_authority_to_alternate_control_bank_or_local_default_candidate(t);
            return;
        }
        FIELD(t, s8, 0xA) = 1;
    }
}

/* Moves the actor to action 2, substate 5 when its target is close, otherwise turns it toward the target. */
void face_target_or_enter_state_two_five(Thing *t) {
    Thing *target = FIELD(t, Thing *, 0x24);

    if (t->unkBD4 < 150.0f && (t->unkC94 & 0x800) && target != NULL && FIELD(target, u8, VER(0x54F, 0x54B)) != 0x90) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 5);
    } else {
        t->rot[1] += S16_ClampAbs(t->unkBD8, t->unkBDA);
    }
    tick_actor_animation_tracks_candidate(t, D_006F4DC0[t->unkBA1].speed);
}

/* Ticks the actor's animation and counts down its wait, then routes it on; moves it to its next step when it has a
   target within 300 units. */
void tick_timed_motion_until_expiry(Thing *t) {
    s16 n;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        return;
    }
    if ((t->unkC94 & 0x800) && FIELD(t, s32, 0x24) != 0 && t->unkBD4 <= 300.0f) {
        t->act[2]++;
        FIELD(t, s16, 0xC) = sample_factor_scaled_actor_timer_from_eight_value_row_candidate(t->unkC86);
    }
}

/* GAME.BIN (File 1 only): motion override, slow turn routes, goal stepping */

#include "common.h"
#include "ver.h"
#include "thing.h"

f32 func_00341860(f32 x);
s32 func_00346C50(const f32 *a, const f32 *b);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);

typedef struct {
    u8 pad0[0x38];
    f32 x;
    f32 y;
    f32 z;
} PosView;

/* Moves the actor five units toward a goal on the ground plane, unless it is already within the threshold. */
void step_actor_five_units_toward_horizontal(Thing *t, f32 *goal, f32 threshold) {
    PosView *v = (PosView *)t;
    f32 dx;
    f32 dz;
    s16 angle;

    dx = goal[0] - v->x;
    dz = goal[2] - v->z;
    if (!(func_00341860(dx * dx + dz * dz) < threshold)) {
        angle = func_00346C50(&v->x, goal);
        v->x = v->x + 5.0f * func_003400C0(angle);
        v->z = v->z + 5.0f * func_00340100(angle);
    }
}

extern f32 D_006F4DC4[];
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 restart);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 step);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

typedef struct {
    u8 pad0[0xC];
    s16 wait;
    s16 timeout;
    u8 pad10[0xBA1 - 0x10];
    u8 profile;
    u8 padBA2[0xBDA - 0xBA2];
    s16 turnRate;
    u8 padBDC[0xC44 - 0xBDC];
    f32 goal[3];
    u8 padC50[0xC94 - 0xC50];
    s32 flags;
    u8 padC98[0xD45 - 0xC98];
    s8 dir;
} ChaseView;

/* Chases the goal while turning toward it, then picks the exit state from the wait, the 0x800 flag and the direction. */
void tick_profile_rate_target_chase_and_select_direction_or_timeout_state(Thing *t) {
    ChaseView *v = (ChaseView *)t;
    s16 n;

    tick_actor_animation_tracks_candidate(t, D_006F4DC4[v->profile * 3]);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, v->goal, v->turnRate / 4);
    if (v->wait <= 0) {
        if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) != 0 && select_actor_height_and_related_flag_action_transition_candidate(t) != 0) {
            return;
        }
    } else {
        n = v->wait - 1;
        v->wait = n;
        if (n <= 0) {
            v->wait = 0;
        }
    }
    if (!(v->flags & 0x800)) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0);
    } else if (v->dir == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
    } else if (v->dir == -1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
    } else {
        n = v->timeout - 1;
        v->timeout = n;
        if (n <= 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        }
    }
}

/* GAME.BIN (File 1 only): chase entry ticks */

#include "common.h"
#include "ver.h"
#include "thing.h"

typedef struct {
    f32 speed;
    f32 mult;
    f32 pad;
} ThingSpeed;

typedef struct {
    u8 pad0[0xA];
    u8 step;
} StepView;

extern ThingSpeed D_006F4DC0[];

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
s32 test_actor_related_target_vertical_and_state_action_admission_candidate(Thing *t);
s32 select_actor_height_and_related_flag_action_transition_candidate(Thing *t);

void tick_chase_entry_until_target_proximity_direction_or_clip_transition(Thing *t) {
    StepView *v = (StepView *)t;
    s16 err;
    s16 lim;
    s8 r;
    u8 idx;

    idx = FIELD(t, u8, 0xBA1);
    r = tick_actor_animation_tracks_candidate(t, FIELD(t, f32, 0xC40) * D_006F4DC0[idx].mult);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + 0xC44), FIELD(t, s16, 0xBDA));
    if (test_actor_related_target_vertical_and_state_action_admission_candidate(t) == 0 || select_actor_height_and_related_flag_action_transition_candidate(t) == 0) {
        lim = FIELD(t, u32, 0xC8C) >> 1;
        err = FIELD(t, s16, 0xBD8);
        if (err >= -lim && err <= lim && FIELD(t, f32, 0xBD4) < 100.0f) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        if (!(FIELD(t, s32, 0xC94) & 0x800)) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        if (FIELD(t, s8, 0xD45) == 1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 7);
            return;
        }
        if (FIELD(t, s8, 0xD45) == -1) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 8);
            return;
        }
        if (r == 1) {
            v->step++;
            func_00678E60(t, FIELD(t, s16, 0xD62), 0);
            activate_actor_animation_track_banks(t);
        }
    }
}

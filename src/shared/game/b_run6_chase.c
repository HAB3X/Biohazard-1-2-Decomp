/* GAME.BIN: chase goal turn tick */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void turn_actor_toward_world_position_with_bounded_step_candidate(Thing *t, f32 *pos, s16 a);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(Thing *t, s32 a);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

void tick_chase_goal_and_turn_until_near_centered_target_or_target_flag_loss(Thing *t) {
    s16 err;
    s16 lim;

    tick_actor_animation_tracks_candidate(t, 1.0f);
    maintain_target_chase_goal_with_periodic_proxy_and_ray_admission_candidate(t, 1);
    turn_actor_toward_world_position_with_bounded_step_candidate(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), 0x40);
    lim = FIELD(t, u32, VER(0xC8C, 0xCA8)) >> 1;
    err = FIELD(t, s16, VER(0xBD8, 0xBF4));
    if (err >= -lim && err <= lim && FIELD(t, f32, VER(0xBD4, 0xBEC)) < 100.0f) {
        route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
        return;
    }
    if (!(FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800)) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x19);
    }
}

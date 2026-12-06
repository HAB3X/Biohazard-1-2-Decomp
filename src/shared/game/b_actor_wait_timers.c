/* GAME.BIN: actor wait timers: two frame timers, the animation result and the target action admission. */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);

void hold_animation_and_enter_target_action_two_five_within_distance_and_yaw_window(Thing *t) {
    s16 yaw;

    tick_actor_animation_tracks_candidate(t, 0.0f);
    if ((FIELD(t, s32, VER(0xC94, 0xCB0)) & 0x800) && t->target != NULL && FIELD(t, f32, VER(0xBD4, 0xBEC)) <= 150.0f) {
        yaw = FIELD(t, s16, VER(0xBD8, 0xBF4));
        if (yaw <= 0x1000 && yaw >= -0x1000) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 5);
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
    }
}

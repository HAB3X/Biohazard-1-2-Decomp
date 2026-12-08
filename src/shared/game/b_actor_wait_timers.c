/* GAME.BIN: actor wait timers: two frame timers, the animation result and the target action admission. */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);

/* Holds the actor's animation and sends it to action 2, substate 5 when its target is in front of it and close. */
void hold_animation_and_enter_target_action(Thing *t) {
    s16 yaw;

    tick_actor_animation_tracks_candidate(t, 0.0f);
    if ((t->unkC94 & 0x800) && t->target != NULL && t->unkBD4 <= 150.0f) {
        yaw = t->unkBD8;
        if (yaw <= 0x1000 && yaw >= -0x1000) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 5);
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 0);
        }
    }
}

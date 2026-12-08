/* GAME.BIN (File 1 only): motion 37 play and reaction tick */

#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
s32 Thing_TakeCandidateTarget(Thing *t);
void request_spatial_actor_sound_bank12(Thing *t, s32 id, s32 a);
s32 turn_actor_yaw_by_signed_error_with_bounded_step_candidate(Thing *t, s16 turn, s16 step);

/* Ticks the actor's reaction and moves it to action 1, substate 6 when it ends, or takes a candidate target. */
void tick_reaction_until_default_related(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 6);
        return;
    }
    if (t->unkB1E == 1) {
        if (Thing_TakeCandidateTarget(t) != 0) {
            request_spatial_actor_sound_bank12(t, 0xE, 0);
            if (FIELD(t, u8, 0xB1F) == 0) {
                save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 0);
                return;
            }
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 2, 1);
        }
    } else if (turn_actor_yaw_by_signed_error_with_bounded_step_candidate(t, FIELD(t, s16, 0x10) - t->rot[1], 0x800) != 0) {
        t->act[2]++;
    }
}

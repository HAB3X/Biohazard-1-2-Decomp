/* GAME.BIN (File 1 only): actor motion phases: play a motion, tick its tracks, then advance, turn or enter the requested state. */

#include "common.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);

/* Clears control bit 0x20 and steps the animation; at its end saves the previous state and enters the next one. */
void clear_control_bit20_and_tick(Thing *t) {
    t->unk54A &= 0xFFDF;
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x24);
    }
}

/* GAME.BIN: actor motion ends that start the next motion and its animation track banks. */

#include "common.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);

/* When the animation reaches its end, moves to the next phase and starts motion 0xA. */
void advance_region_sequence_motion_69(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
        t->act[2]++;
        func_00678E60(t, 0xA, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x5F with a four-step cycle. */
void advance_first_paired_transition_clip(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x5F, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x5F with a four-step cycle. */
void advance_second_paired_transition_clip(Thing *t) {
    if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, 0x5F, 0);
        activate_actor_animation_track_banks(t);
    }
}

/* GAME.BIN, File 2 only: motion requests that start a motion unless it is already the second track's. */

#include "common.h"
#include "object.h"

void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start,
                                                                           f32 blend);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation. */
void func_00548E30(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation. */
void func_005628D0(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

/* Starts the motion on all tracks when the actor is not already in it, otherwise steps the animation. */
void func_0057A6E0(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, motion, 0.0f, 10.0f);
    } else {
        tick_actor_animation_tracks_candidate(o, 1.0f);
    }
}

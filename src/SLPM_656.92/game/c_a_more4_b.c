#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"

void func_0062E170(DrawObjFull *o);
void select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void activate_actor_animation_track_banks(DrawObjFull *o);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(DrawObjFull *t, s32 motion);
void func_0062E170(DrawObjFull *o);
void initialize_descriptor64_then_tick_animation_in_two_phases_candidate(DrawObjFull *o);
void play_reaction_motion20_until_completion_then_select_health_dependent_recovery(DrawObjFull *o);

/* Starts motion 0x64 on all tracks in its first phase and steps the animation in its second. */
void initialize_descriptor64_then_tick_animation_in_two_phases_candidate(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_all_track_motion_from_actor_bank51c_adapter_candidate_0055E740(o, 0x64, 0.0f, 0.0f);
        activate_actor_animation_track_banks(o);
        break;
    case 1:
        tick_actor_animation_tracks_candidate(o, 1.0f);
        break;
    }
}

/* Plays reaction motion 0x20 and, when it ends, picks the recovery that matches the actor's health. */
void play_reaction_motion20_until_completion_then_select_health_dependent_recovery(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        select_category_motion_with_previous_state_blend_and_special_initial_frame_policy(o, 0x20);
        break;
    case 1:
        if ((s8)tick_actor_animation_tracks_candidate(o, 1.0f) > 0) {
            func_0062E170(o);
        }
        break;
    }
}

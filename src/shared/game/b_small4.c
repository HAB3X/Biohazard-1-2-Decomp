/* GAME.BIN: small functions of the actors, jobs and the lights (fourth pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"

extern u8 D_0023BF7C;
extern void *D_007122A0[];
extern void *D_0023BF58;

void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
void activate_actor_animation_track_banks(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_6c_state_and_initialize_requested_action_candidate(Thing *t, s32 act, s32 step);
void configure_all_animation_tracks_from_category_motion_descriptor_candidate(Thing *t, s16 motion, f32 start, f32 blend);
void RoomLightSet_Select(u8 a);
void RoomLightSet_LightOn(u8 a);
void RoomLight_SetCurrent(u8 kind);
void *allocate_lighting_primary_record(void *def, u8 group, u8 kind);
void *allocate_lighting_auxiliary_record(void *a, void *b);

/* Plays motion 0x15, then returns the actor to its state when the animation ends. */
void play_actor_6c_motion_15_and_return(Thing *t) {
    t->unkBA5 = 1;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x15, 0.0f);
        activate_actor_animation_track_banks(t);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) == 1) {
            save_actor_6c_state_and_initialize_requested_action_candidate(t, 1, 4);
        }
        break;
    }
}

#ifdef VERSION_F2
void func_0057CB50(Thing *t, s16 motion, f32 start, f32 blend);
#endif
/* Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing. */
void func_006BBF30(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)D_0023BF7C;

    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
#ifdef VERSION_F2
        func_0057CB50(t, motion, 0.0f, blend);
#else
        configure_all_animation_tracks_from_category_motion_descriptor_candidate(t, motion, 0.0f, blend);
#endif
        return;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Switches on the room's default lights and allocates 32 lighting records and one auxiliary record. */
void instantiate_default_lighting_handles(void) {
    s32 i;

    RoomLightSet_Select(0);
    i = 0;
    do {
        RoomLightSet_LightOn(i);
        i++;
    } while (i < 0x20);
    RoomLight_SetCurrent(0);
    i = 0;
    do {
        D_007122A0[i] = allocate_lighting_primary_record(0, 0, 3);
        i++;
    } while (i < 0x20);
    D_0023BF58 = allocate_lighting_auxiliary_record(0, 0);
}

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "job.h"

extern u8 D_24B1D0;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_0057CB50(Thing *t, s16 motion, f32 start, f32 blend);
void func_006F1F50(Thing *t, s32 motion);
void func_006F21E0(Thing *t, s32 motion);

/* Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing. */
void func_006F1F50(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)D_24B1D0;

    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        func_0057CB50(t, motion, 0.0f, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

/* Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing. */
void func_006F21E0(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)D_24B1D0;

    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        func_0057CB50(t, motion, 0.0f, blend);
        return;
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

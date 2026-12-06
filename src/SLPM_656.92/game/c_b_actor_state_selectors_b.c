#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_0057CB50(Thing *t, s16 motion, f32 a, f32 b);

void ensure_actor_6c_motion_without_blend_then_advance_one_step_candidate(Thing *t, s32 motion, f32 start) {
    if (t->unk520 != motion) {
        func_0057CB50(t, motion, start, 0.0f);
    }
    tick_actor_animation_tracks_candidate(t, 1.0f);
}

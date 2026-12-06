#include "common.h"
#include "thing.h"
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00678E60(Thing *t, s32 motion, s8 mode);

void f2_func_0067C2D0(Thing *t);

void f2_func_0067C2D0(Thing *t) {
    tick_actor_animation_tracks_candidate(t, 1.0f);
    if (FIELD(t, f32, 0x1E4) >= 12.0f) {
        t->act[2]++;
        func_00678E60(t, 0x1B, 0);
    }
}

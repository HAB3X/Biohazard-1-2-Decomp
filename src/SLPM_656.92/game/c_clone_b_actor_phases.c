#include "common.h"
#include "thing.h"
#include "ver.h"

void select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(Thing *t, s32 motion, f32 start);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void save_actor_6c_state_and_dispatch_variant_default_action_candidate(Thing *t);
void func_006A94F0(Thing *t);

void func_006A94F0(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        select_actor_6c_motion_with_state_dependent_blend_or_advance_existing_candidate(t, 0x15, 0.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            save_actor_6c_state_and_dispatch_variant_default_action_candidate(t);
        }
        break;
    }
}

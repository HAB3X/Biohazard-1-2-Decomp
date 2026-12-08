#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern u8 D_0023BF7C;
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_0057CC60(Thing *t, s16 motion, f32 start, f32 blend);

/* Whether the actor is in action 3 at step 2, 3, 4, 5, 7 or 9 (File 2 numbers its steps one higher from step 5 on). */
static s32 test_actor_primary_three_substates_two_three_four_six_eight_candidate(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 7) {
        return 1;
    }
    return t->act[1] == 9;
}

/* Whether the actor is neither in one of those action 3 steps nor in action 4 at step 0, 2 or 7 to 11. */
s32 test_actor_state_outside_specific_primary_three_four_actions_candidate(Thing *t) {
    if (test_actor_primary_three_substates_two_three_four_six_eight_candidate(t)) {
        return 0;
    }
    if (t->act[0] == 4) {
        if (t->act[1] == 0) {
            return 0;
        }
        if (t->act[1] == 2) {
            return 0;
        }
        if (t->act[1] == 7) {
            return 0;
        }
        if (t->act[1] == 8) {
            return 0;
        }
        if (t->act[1] == 9) {
            return 0;
        }
        if (t->act[1] == 10) {
            return 0;
        }
        if (t->act[1] == 11) {
            return 0;
        }
    }
    return 1;
}

/* Switches the actor to a motion, turning it half a circle first when it leaves certain motions, with a blend while in action 1. */
void select_actor_6d_motion_descriptor_with_exit_yaw_and_conditional_blend_candidate(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;
    s16 cur = t->unk520;

    if (cur != motion) {
        if (cur == 0x11) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x18) {
            t->rot[1] += 0x8000;
        } else if (cur == 0x1B) {
            t->rot[1] += 0x8000;
        } else if (cur == 0xC) {
            t->rot[1] += 0x8000;
        }
        if (t->act[0] == 1 && cur != 2 && cur != 3 && cur != 0x11 && cur != 0x16 && cur != 5 && cur != 0xC) {
            blend = 5.0f * D_0023BF7C;
        }
        func_0057CC60(t, motion, start, blend);
    } else {
        tick_actor_animation_tracks_candidate(t, 1.0f);
    }
}

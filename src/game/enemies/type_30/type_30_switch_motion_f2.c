/* FILE 2 ONLY | game > enemies > type 30 > type_30_switch_motion_f2.c */
/* Enemy type 30 (File 2): starts a motion with a blend that fits its action. */
#include "common.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "actor_steps_f2.h"
#include "gamma_hunter.h"
#include "enums/act_type_30.h"


/* Starts the given motion with a blend that fits the actor's action, or ticks its animation when the motion is
   already playing.
   File 2 only. */
void switch_motion_with_action_blend(Thing *t, s32 motion) {
    f32 blend = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
        if (t->act[0] == 1) {
            if (cur != 7 && cur != 0xC && cur != 0xF) {
                blend = 10.0f;
            }
        } else if (t->act[0] == TYPE_30_ACT_ATTACK) {
            if (cur == 8) {
                blend = 10.0f;
            }
        }
        Enemy_StartMotionF2(t, motion, 0.0f, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

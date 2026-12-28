/* FILE 2 ONLY | game > enemies > type 30 > type_30_switch_motion_f2.c */
/* Enemy type 30, File 2: starting its animations.

   Games: File 2 only.
   Versions: Japanese. */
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


/* Start an animation for enemy type 30 (File 2's copy of the one in type_30_motion_and_target.c). While it moves
   (action 1) the change blends over 10 frames (a third of a second), except from animations 7, 0xC and 0xF; in an
   attack (action 2) only from
   animation 8. When it is already playing that animation, it just moves on a frame.

   When the game runs it: as most steps begin. In: t, the enemy; motion, the animation's number. Out: nothing.
   Name: worked out from what it does (first given by a fan's label list).

   Games: File 2 only.
   Versions: Japanese. */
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
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    }
}

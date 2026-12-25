/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_motion_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own copy of changing its motion without a blend, with the helper
   it calls. File 1 has the same code once, at other addresses.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "alpha_hunter_actions.h"
void Enemy_StartMotionLayers(void *t, s16 motion, f32 start, f32 blend);

/* Starts the motion without blending, or steps the animation when the actor is already in it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_ChangeMotionNoBlendF2(DrawObjFull *o, s32 motion) {
    if (o->motion != motion) {
        Enemy_StartMotionLayers(o, motion, 0.0f, 0.0f);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

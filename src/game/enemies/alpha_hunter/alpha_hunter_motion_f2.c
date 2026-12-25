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

/* File 2: starts a new motion for the hunter with no easing: it snaps straight into the new pose instead of blending
   from the old one; when it is already in that motion, the motion just runs on one frame. File 2's steps call it
   after a half-turn, on landings and when they need an instant change.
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

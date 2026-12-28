/* BOTH GAMES | game > enemies > severed arms > severed_arms_set_motion.c */
/* The pair of severed arms (enemy type 59): starting or carrying on an animation.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "actor_steps_f2.h"
#include "regis_licker.h"
#include "enums/act_severed_arms.h"

/* File 2's function for starting an animation has another name. */
#ifdef VERSION_F2
#define Enemy_StartMotion Enemy_StartMotionLayers
#endif
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Plays one of the arms' animations: starts it if it is not the one playing, otherwise moves it on by one frame.

   In: t, the arms; motion, the animation's number (0 to 2 waving, 4 and 7 holding, 5 and 8 letting go, 9 bursting out,
   10 flinching). Out: nothing. A new animation is mixed in over 10 frames (blending, so the change looks smooth),
   except during set-up (action 0), where it starts at once.
   When the game runs it: each frame of the arms' steps that play an animation.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
void SeveredArms_SetMotion(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)gFrameStep;

    if (t->motion != motion) {
        if (t->act[0] == SEVERED_ARMS_ACT_INIT) {
            blend = 0.0f;
        }
        Enemy_StartMotion(t, motion, 0.0f, blend);
        return;
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

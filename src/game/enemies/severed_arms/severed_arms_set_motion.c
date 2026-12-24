/* BOTH GAMES | game > enemies > severed arms > severed_arms_set_motion.c */
/* GAME.BIN: an enemy's short motion, another kind's motion start, and the room's default lights. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "actor_steps_f2.h"
#include "regis_licker.h"
#include "enums/act_severed_arms.h"

/* File 2 has this function at 0x57CB50. */
#ifdef VERSION_F2
#define Enemy_StartMotion Enemy_StartMotionLayers
#endif
void Enemy_StartMotion(Thing *t, s16 motion, f32 start,
                                                                              f32 blend);

/* Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing.
   Both games. */
void SeveredArms_SetMotion(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)gFrameStep;

    if (t->motion != motion) {
        if (t->act[0] == SEVERED_ARMS_ACT_INIT) {
            blend = 0.0f;
        }
        Enemy_StartMotion(t, motion, 0.0f, blend);
        return;
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

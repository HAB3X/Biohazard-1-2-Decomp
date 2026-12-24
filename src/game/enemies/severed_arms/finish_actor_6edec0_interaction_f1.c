/* FILE 1 ONLY | game > enemies > severed arms > finish_actor_6edec0_interaction_f1.c */
/* GAME.BIN (File 1 only): paired motion bank wait timers and the interaction actor's begin and finish steps. */

#include "common.h"
#include "thing.h"
#include "actor_steps_f2.h"


/* Steps the interaction animation and, when it ends, puts the actor in action 3.
   File 1 only. */
void SeveredArms_FinishGrab(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        SeveredArms_StartAction(t, 3, 0);
    }
}

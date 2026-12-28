/* FILE 1 ONLY | game > enemies > severed arms > finish_actor_6edec0_interaction_f1.c */
/* The pair of severed arms (enemy type 59), File 1: the end of a grab.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "actor_steps_f2.h"

/* The last pieces of the grab: the arms play their letting-go animation to its end, then draw back (action 3).

   When the game runs it: once a frame in the grab's pieces 4 and 5.
   In: t, the arms. Out: nothing.

   How the games differ: File 2's is SeveredArms_LetGoStep.

   Games: File 1 only.
   Versions: Japanese. */
void SeveredArms_FinishGrab(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        SeveredArms_StartAction(t, 3, 0);
    }
}

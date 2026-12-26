/* FILE 2 ONLY | game > enemies > severed arms > severed_arms_let_go_f2.c */
/* The pair of severed arms (enemy type 59), File 2: the end of a grab, and starting an action.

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

void SeveredArms_StartAction(Thing *t, s32 a, s32 b);
void SeveredArms_SetStepTimers(Thing *t);

/* The last pieces of the grab: the arms play their letting-go animation to its end, then draw back (action 3) and clear
   enemy flag 0x2000.

   When the game runs it: once a frame in the grab's pieces 4 and 5.
   In: t, the arms. Out: nothing.
   Name: worked out from what it does.

   How the games differ: File 1's is SeveredArms_FinishGrab.

   Games: File 2 only.
   Versions: Japanese. */
void SeveredArms_LetGoStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        SeveredArms_StartAction(t, 3, 0);
        t->enemyFlags &= ~0x2000;
    }
}

/* Starts an action and step from their beginning.

   In: t, the arms; act, the action; step, the step. Out: nothing; the action they were in is kept in prevAct, the new
   step's wait is set, and (online) the other players are told.
   When the game runs it: whenever one of the arms' steps hands over to the next.
   Name: worked out from what it does.

   How the games differ: File 1's copy is in severed_arms_start_action.c.

   Games: File 2 only.
   Versions: Japanese. */
void SeveredArms_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    SeveredArms_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

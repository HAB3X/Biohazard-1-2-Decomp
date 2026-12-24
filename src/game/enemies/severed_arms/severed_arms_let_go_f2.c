/* FILE 2 ONLY | game > enemies > severed arms > severed_arms_let_go_f2.c */
/* Pair of severed arms (type 59). */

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

/* Sets the actor's byte 0x32 to 0xFF and, when the animation ends, puts it in action 3 and clears flag 0x2000.
   File 2 only. */
void SeveredArms_LetGoStep(Thing *t) {
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        SeveredArms_StartAction(t, 3, 0);
        t->enemyFlags &= ~0x2000;
    }
}

/* Saves the actor's action and moves it to the given action and substate with fresh counters.
   File 2 only. */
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

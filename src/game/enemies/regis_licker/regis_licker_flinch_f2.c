/* FILE 2 ONLY | game > enemies > regis licker > regis_licker_flinch_f2.c */
/* The Regis Licker (enemy type 20), File 2: two of its recoils from a hit, and going on after one.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "job.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "alpha_hunter_actions.h"
#include "enums/act_regis_licker.h"

void RegisLicker_StartMotion(DrawObjFull *o, s32 motion, f32 start);
void RegisLicker_AfterHitStep(DrawObjFull *o);

void RegisLicker_SetStepTimers(Thing *t);

/* Hurt, step 1: the Regis Licker recoils (animation 0xE); when the animation ends it goes on by its health
   (RegisLicker_AfterHitStep).
   When the game runs it: every frame of hurt step 1. ("Second" in its name: the second of its three flinch steps,
   counting step 0.)
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RegisLicker_FlinchSecondStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(o, 0xE, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            RegisLicker_AfterHitStep(o);
        }
        break;
    }
}

/* Hurt, step 2: the Regis Licker recoils harder (animation 0xF); when the animation ends it goes on by its health.
   When the game runs it: every frame of hurt step 2.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void RegisLicker_FlinchThirdStep(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        RegisLicker_StartMotion(o, 0xF, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            RegisLicker_AfterHitStep(o);
        }
        break;
    }
}

/* Sends the Regis Licker on after a hit: to the three slashes (action 2, step 3) when its timer0 is running, else to
   idling (action 1, step 0) with the step's wait set. (Online) the other players are told.
   When the game runs it: from its next-action choice (RegisLicker_ChooseNextAction).
   Name: worked out from what it does.

   How the games differ: File 1's is RegisLicker_ResumeAfterHit.

   Games: File 2 only.
   Versions: Japanese. */
void RegisLicker_ChooseAttackOrMove(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->timer0 != 0) {
        t->act[0] = REGIS_LICKER_ACT_RUN_ATTACK_ACTION;
        t->act[1] = 3;
    } else {
        t->act[0] = REGIS_LICKER_ACT_RUN_IDLE_ACTION;
        t->act[1] = 0;
        RegisLicker_SetStepTimers(t);
    }
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

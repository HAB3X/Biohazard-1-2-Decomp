/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_f2.c */
/* Gamma hunter (type 23), File 2: getting up from the water, starting to move and picking a random variant.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames, 30 a second in play. A count written N / gFrameStep is in 60ths of a second
   (gFrameStep is 2 in play), so 60 / gFrameStep is one second. Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "message.h"
#include "actor_f2.h"
#include "gamma_hunter.h"
#include "actor_steps_f2.h"
#include "enums/act_gamma_hunter.h"


void GammaHunter_ChooseAction(Thing *o);


/* Action 4, step 7: the gamma hunter gets up with the last of its three get-up motions (0x34). If it had no health it
   is refilled and the other players' machines are told (message 8, online). Its set's restart timer is turned off
   (0xFF), its knock-down count reset and its set no longer marked down or dead. When the motion ends it chooses its
   next action.
   Runs every frame it is in action 4, step 7; you see it rise again.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_GetUpLastStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        GammaHunter_PlayMotion(t, 0x34, 0.0f);
        if (t->hp <= 0) {
            t->hp = t->maxHp;
            Enemy_SendChangedMessage(t, 8);
        }
        gEnemySetTimer[t->set] = 0xFF;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Starts action 1 (moving about) at step 0, a pause, or step 1, walking its route. When it was pausing, it walks on
   with a chance of 7 in 10 in water (3 in 10 it pauses again) and 9 in 10 on land; otherwise it pauses.
   Called when it loses interest in its target or a wait runs out; you see it wander off.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_StartMoving(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = GAMMA_HUNTER_ACT_MOVE;
    t->act[2] = 0;
    t->act[3] = 0;
    /* @bug: act[0] was set to 1 just above, so this test only looks at the step; File 1 tests the action it had
       before. */
    if (t->act[0] == GAMMA_HUNTER_ACT_MOVE && t->act[1] == 0) {
        if (t->inWater != 0) {
            if (random_number(1) % 10 < 3) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        } else {
            if (random_number(1) % 10 <= 0) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        }
    } else {
        t->act[1] = 0;
    }
    GammaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Picks at random (a coin toss: random_number(1) & 1) which of its two motion variants a step will use, in action 1
   steps 0, 2 and 6, and action 3 step 0.
   Called by GammaHunter_SetStepTimers whenever a step starts; you see it turn left or right, or flinch one way or the
   other.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_RollVariant(DrawObjFull *o) {
    if (o->act[0] == GAMMA_HUNTER_ACT_MOVE) {
        switch (o->act[1]) {
        case 0:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        case 6:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        case 2:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        }
    } else if (o->act[0] == GAMMA_HUNTER_ACT_HURT) {
        if (o->act[1] == 0) {
            o->act[3] = (u16)random_number(1) & 1;
        }
    }
}

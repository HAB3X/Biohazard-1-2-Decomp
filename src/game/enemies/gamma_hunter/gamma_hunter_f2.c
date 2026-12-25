/* FILE 2 ONLY | game > enemies > gamma hunter > gamma_hunter_f2.c */
/* Gamma hunter (type 23), File 2: getting up from the water, starting to move and picking a random variant.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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


/* Action 4, step 7: gets up with the last of its three get-up motions, refilling its health if it had none; when
   the motion ends it chooses its next action.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            GammaHunter_ChooseAction(t);
        }
        break;
    }
}

/* Starts action 1, step 0 or 1 by chance (File 2 tests the action it has just set, so the test only looks at the
   step).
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

/* Picks at random which of its two motion variants a step will use (action 1 steps 0, 2 and 6, and action 3 step 0).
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

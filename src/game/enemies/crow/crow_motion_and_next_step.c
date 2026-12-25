/* BOTH GAMES | game > enemies > crow > crow_motion_and_next_step.c */
/* The crow (enemy type 5): changing its motion (Crow_SetMotion), choosing its next step in the moving action, and
   starting an action (Crow_StartAction).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: play runs at 30 frames a second. A count written N / gFrameStep (the frame step, 2 in play) lasts N 60ths
   of a second, so 60 / gFrameStep is one second. Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "gamedecl.h"
#include "crow.h"
#include "enemy_update.h"
#include "alpha_hunter_actions.h"
#include "game_enemies_crow_decls.h"


/* Starts a new motion (animation) for the crow, only when it is playing a different one. While moving about
   (action 1) the change is blended in, with a blend value of 5 times the frame step (10 in play); in step 11 the
   blend value is negative (what that does is not known yet). In every other action the new motion starts at
   once, without a blend.
   Called by every crow step that changes its animation.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Crow_SetMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (t->act[1] == 11) {
                blend = -5.0f * gFrameStep;
            } else {
                blend = 5.0f * gFrameStep;
            }
        } else if (t->act[0] == 5) {
            blend = 0.0f;
        }
#ifdef VERSION_F2
        Enemy_StartMotionLayers(t, motion, start, blend);
#else
        Enemy_StartMotion(t, motion, start, blend);
#endif
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/crow/crow_attack_steps_f2.c. */
/* Chooses the crow's next step when it is not after anyone, and tells the other players. Each crow has one of four
   rows of three standing steps (its variant, a version of the crow type, picks the row). From a step in its row it
   moves at random to one of the other two; from any step of 7 or more (flying) it goes to step 9 (coming down to land).
   Runs when a standing crow's wait is over; you see it change to another fidget, or land.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in crow_attack_steps_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Crow_ChooseNextMoveStep(Thing *t) {
    s8 i;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_006D8030[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->nextStep = D_006D8030[(u8)t->unkB9F & 3][(s8)((i + (random_number(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->nextStep = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Crow_StartStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* With a target, takes off (action 1, step 7); but when its interest in the target is under 250 (of 8191) and its
   stir timer is 0, it only goes on to its next standing step.
   Runs when a standing crow has watched someone for a while; you see it take off, or carry on standing.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_TakeOffOrChooseNextStep(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->timer3 == 0 && t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 249) {
        Crow_ChooseNextMoveStep(t);
        return;
    }
    t->nextStep = 7;
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    t->act[3] = 0;
    t->act[2] = 0;
    Crow_StartStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts an action at a step: it remembers the action and step it was in, starts the new step's timers and tells the
   other players (message 1).
   Runs whenever File 1's crow moves to a new action, such as back to flying after an attack.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Crow_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Crow_StartStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

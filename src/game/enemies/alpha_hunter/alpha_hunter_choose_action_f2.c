// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_choose_action_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own version of choosing its next action, with
   the tests it uses.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "thing.h"
#include "options.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "alpha_hunter.h"
#include "actor_steps_f2.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "enums/act_alpha_hunter.h"
s32 AlphaHunter_TryStartAttackF2(Thing *t);

/* Picks the next action when the character has a target: an idle or roaming step while its score for the target is
   below 250, else a new target step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void AlphaHunter_ChooseNextAction(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (Enemy_IsRunByThisMachine(t) == 0) {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2;
        t->act[1] = 0;
        AlphaHunter_SetStepTimers(t);
        return;
    }
    if ((u8)t->targetIsNpc == 2) {
        if (t->interest[(u8)t->targetIsNpc][0] < 0xFA) {
            AlphaHunter_StartIdleOrRoam(t);
            return;
        }
    } else {
        if (t->interest[(u8)t->targetIsNpc][t->targetIndex] < 0xFA) {
            AlphaHunter_StartIdleOrRoam(t);
            return;
        }
    }
    if (AlphaHunter_TryStartAttackF2(t) == 0) {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION_F2;
        t->act[1] = 3;
        AlphaHunter_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

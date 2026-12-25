// cc: mwcps2-3.0b52-030722 -O3 -str readonly
/* FILE 2 ONLY | game > enemies > alpha hunter > alpha_hunter_choose_action_f2.c */
/* The alpha hunter, MA-124 (enemy type 22): File 2's own version of choosing its next action, with
   the tests it uses.

   When the game runs them: the steps call it when they end or need a new plan. Distances are game units.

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

/* Picks the alpha hunter's next action when it has a target. The steps call it when they end (a flinch, a hop, a
   swing, standing and aiming); what the player sees is the hunter going for them, or losing interest.
     - a hunter run by another player's machine (online) just goes back to idling (action 1, step 0); that machine
       sends what it does
     - while its interest in the target (a score it keeps for each player and NPC from what it sees) is below 250, it
       idles or roams (AlphaHunter_StartIdleOrRoam)
     - otherwise it tries to start an attack (AlphaHunter_TryStartAttackF2); with none it starts the chase (action 1,
       step 3) with fresh step timers and tells the other players' machines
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

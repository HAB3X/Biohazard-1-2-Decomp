/* BOTH GAMES | game > enemies > regis licker > regis_licker_choose_next_action.c */
/* The Regis Licker (enemy type 20): choosing what it does next.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "effect.h"
#include "item.h"
#include "job.h"
#include "regis_licker.h"
#include "enums/act_regis_licker.h"

#ifdef VERSION_F2
void RegisLicker_ChooseAttackOrMove(Thing *t);   /* File 2 calls this where File 1 resets */
#else
void RegisLicker_ResumeAfterHit(Thing *o);
#endif

/* Chooses the Regis Licker's next action and step.

   When the game runs it: when one of its steps ends.
   In: t, the licker. Out: nothing; act[0] and act[1] are set, the step's wait is set, and (online) the other players
   are told. Without a target, nothing changes.
        its interest in the target (unkBF8, the enemy's interest: a score that builds while it senses someone; 4000
        is strong) has dropped under 250: go on as after a hit (idle, or the three slashes when its
        timer says so)
        its timer0 is running: the three slashes (action 2, step 3)
        the target cannot be attacked, or is above its head: idle
        the target is within an eighth of a turn of straight ahead: within 100 game units, the tongue (step 1);
        within 400, the aimed slash (step 0); further, idle
        otherwise: turn to face the target (action 1, step 1)
   Name: worked out from what it does.

   How the games differ: the "cannot be attacked" marks of the target's status are 0x02000000 in File 1 and 0x8DC8 in
   File 2 (a set of status marks; which states they are is not known yet).

   Games: Both games.
   Versions: Japanese. */
void RegisLicker_ChooseNextAction(Thing *t) {
    DrawObjFull *target = t->target;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    t->contactFlags |= 1;
    if (t->unkBF8[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        VER(RegisLicker_ResumeAfterHit, RegisLicker_ChooseAttackOrMove)(t);
        return;
    }
    if (t->timer0 != 0) {
        t->act[0] = REGIS_LICKER_ACT_RUN_ATTACK_ACTION;
        t->act[1] = 3;
    } else if ((target->status & VER(0x02000000, 0x8DC8)) ||
               ((RegisBones *)t->model)->headBone->world[3][1] < target->unk38[1]) {
        t->act[0] = REGIS_LICKER_ACT_RUN_IDLE_ACTION;
        t->act[1] = 0;
    } else if (t->targetAngle < 0x2000 && t->targetAngle > -0x2000) {
        if (t->targetDist <= 100.0f) {
            t->act[0] = REGIS_LICKER_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 1;
        } else if (t->targetDist <= 400.0f) {
            t->act[0] = REGIS_LICKER_ACT_RUN_ATTACK_ACTION;
            t->act[1] = 0;
        } else {
            t->act[0] = REGIS_LICKER_ACT_RUN_IDLE_ACTION;
            t->act[1] = 0;
        }
    } else {
        t->act[0] = REGIS_LICKER_ACT_RUN_IDLE_ACTION;
        t->act[1] = 1;
    }
    RegisLicker_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

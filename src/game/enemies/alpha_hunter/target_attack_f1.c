// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > alpha hunter > target_attack_f1.c */
/* Alpha Hunter (type 22): selecting an attack step when in range of its target.

   When the game runs it: every frame of the steps that look for an attack (standing and aiming, the chase, the
   approach). Times are written in 60ths of a second divided by gFrameStep (2 at 30 frames a second), so 180 /
   gFrameStep is 3 seconds. Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "alpha_hunter.h"
#include "alpha_hunter_actions.h"
#include "enums/act_alpha_hunter.h"
#include "enums/scenario.h"

/* Tries to start an attack at the hunter's target; returns 1 when it started one (the player sees the hunter swing or
   pounce), 0 when not. The steps that look for an attack call it every frame (AlphaHunter_ChaseTarget,
   AlphaHunter_ApproachTarget, AlphaHunter_StandAndAim), and AlphaHunter_ChooseNextAction when a step ends.
   It starts none when: the hunter is run by another player's machine (online; that machine decides), it has no
   target, its interest in the target (a score it keeps for each player and NPC from what it sees) is under 250, the
   target is in one of several states (its status switches 0x02000178, or its action 5), or it is attacking already.
   Otherwise, in this order:
     - within 100 game units: step 0 (AlphaHunter_AttackWeakTarget) at a target on a quarter of its health or less,
       else step 5 (AlphaHunter_CloseAttack)
     - within 150, when the hunter's mid-range wait is over: step 3 at a target with nothing in its
       hands, else a random one of steps 0, 1 and 5; that wait then starts again: 3 seconds
     - within 200, when its second wait is over and the hunter has a third of its health or less or the target
       a quarter or less: step 2 (the tracking attack); that wait then starts again: 5 seconds
     - the pounce (step 4) at a target almost straight ahead (within 0x1000, about 22 degrees, either side): during
       the approach (action 1, step 4) once its timer is down to 4 seconds or less, or just after a flinch (action 3,
       step 0) at 150 game units or more. Not in room 24 (0x18) of Below Freezing Point, where it never pounces
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 AlphaHunter_TryStartAttack(Thing *t) {
    HunterTarget *p = (HunterTarget *)t->target;
    HunterStepSet steps = gAlphaHunterMidRangePicks;

    if (Enemy_IsRunByThisMachine(t) == 0) {
        return 0;
    }
    if (p == NULL) {
        return 0;
    }
    if (t->unkBF8[(u8)t->targetIsNpc][t->targetIndex] < 250) {
        return 0;
    }
    if ((p->statusFlags & 0x02000178) || p->act[0] == 5) {
        return 0;
    }
    if (t->act[0] == ALPHA_HUNTER_ACT_RUN_ATTACK_ACTION) {
        return 0;
    }
    if (t->targetDist <= 100.0f) {
        if (p->hp <= p->maxHp / 4) {
            AlphaHunter_ChangeAction(t, 2, 0);
        } else {
            AlphaHunter_ChangeAction(t, 2, 5);
        }
        AlphaHunter_ClearAim(t);
        AlphaHunter_AimBodyAtTarget(t, 0);
        return 1;
    }
    if (gHunterWork->midCooldown <= 0 && t->targetDist <= 150.0f) {
        gHunterWork->midCooldown = 180 / gFrameStep;
        if (p->equipKind == 0 || p->equipKind == 0x80) {
            AlphaHunter_ChangeAction(t, 2, 3);
        } else {
            random_number(1);
            AlphaHunter_ChangeAction(t, 2, steps.v[random_number(1) & 3]);
        }
        AlphaHunter_ClearAim(t);
        AlphaHunter_AimBodyAtTarget(t, 0);
        return 1;
    }
    if (gHunterWork->wideCooldown <= 0 && (t->hp <= t->maxHp / 3 || p->hp <= p->maxHp / 4) && t->targetDist <= 200.0f) {
        gHunterWork->wideCooldown = 300 / gFrameStep;
        AlphaHunter_ChangeAction(t, 2, 2);
        AlphaHunter_ClearAim(t);
        AlphaHunter_AimBodyAtTarget(t, 0);
        return 1;
    }
    if (gOptions.scenario != SCENARIO_BELOW_FREEZING_POINT || gOptions.room != 0x18) {
        if (!(t->targetAngle >= 0x1000 || t->targetAngle <= -0x1000)) {
            if (t->act[0] == ALPHA_HUNTER_ACT_RUN_MOVE_ACTION && t->act[1] == 4) {
                if (t->unkE <= 240 / gFrameStep) {
                    AlphaHunter_ChangeAction(t, 2, 4);
                    AlphaHunter_ClearAim(t);
                    AlphaHunter_AimBodyAtTarget(t, 0);
                    return 1;
                }
            } else if (t->prevAct[0] == 3 && t->prevAct[1] == 0 && !(t->targetDist < 150.0f)) {
                AlphaHunter_ChangeAction(t, 2, 4);
                AlphaHunter_ClearAim(t);
                AlphaHunter_AimBodyAtTarget(t, 0);
                return 1;
            }
        }
    }
    return 0;
}

// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > alpha hunter > target_attack_f1.c */
/* Alpha Hunter (type 22): selecting an attack step when in range of its target.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

#include "alpha_hunter.h"
#include "alpha_hunter_actions.h"
#include "enums/act_alpha_hunter.h"
#include "enums/scenario.h"

/* Checks whether the hunter owns the room and can attack its target, choosing a close slash (fatal when the target is
   at a quarter health or below), a mid-range cooldown slash, a 200-range low-health slash, or a forward pounce.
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

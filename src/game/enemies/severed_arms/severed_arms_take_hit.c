/* BOTH GAMES | game > enemies > severed arms > severed_arms_take_hit.c */
/* Pair of severed arms (type 59). */

#include "common.h"
#include "severed_arms.h"
#include "ver.h"
#include "g_mutant_actions.h"
#include "enums/act_severed_arms.h"
#include "enums/actor_type.h"

void Enemy_StartReactionTimerAtStep(Thing *t, s32 step);

/* Resolves hit damage on the severed arms, interrupts any active grab, plays a hit sound, and starts the reaction or
   knockdown.

   Both games. */
s32 SeveredArms_TakeHit(Thing *t, s32 unused) {
    DrawObjFull *attacker;
    u8 death;

    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (attacker != NULL && (attacker->type == ACTOR_TYPE_PLAYER || attacker->type == ACTOR_TYPE_NPC)) {
            ((Thing *)attacker)->grabAnswer = 6;
        }
    }
    if (attacker != NULL) {
        t->hitWhere = (((Geom_HeadingTo(t->pos, attacker->pos) - t->rot[1]) & 0xFFFFU) + 0x4000 & 0xFFFFU) >> 15;
    } else {
        t->hitWhere = 0;
    }
    gHitEffects[t->hitKind](t, 0x3B);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C(attacker);
    }
    death = Enemy_ApplyHitDamage(t, attacker, 1000);
    if (death == 2) {
        death = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    request_spatial_actor_sound_bank12(t, (s32)random_number(1) % 2 + 48, 0);
    if (t->act[0] == SEVERED_ARMS_ACT_RUN_ATTACK_ACTION) {
        t->contactFlags |= 1;
        switch (t->act[1]) {
        case 1:
            if (t->act[2] < 5) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                    t->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                if (death) {
                    enter_action_four(t);
                } else {
                    enter_action_3_and_test_part(t);
                }
            } else if (death) {
                enter_action_four(t);
            } else {
                Knockback_StartRandomPair(
                    D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
            }
            break;
        default:
            if (death) {
                enter_action_four(t);
            } else {
                enter_action_3_and_test_part(t);
            }
            break;
        }
    } else if (t->act[0] == SEVERED_ARMS_ACT_HURT) {
        Knockback_StartRandomPair(
            D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
    } else if (t->act[0] == 4) {
        Knockback_StartRandomPair(
            D_0023B260, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
    } else if (death) {
        enter_action_four(t);
    } else {
        enter_action_3_and_test_part(t);
    }
    if (death == 1) {
        Enemy_StartReactionTimerAtStep(t, 0);
        gEnemySetsDead[t->set * 0x60] = 1;
    }
    return 1;
}

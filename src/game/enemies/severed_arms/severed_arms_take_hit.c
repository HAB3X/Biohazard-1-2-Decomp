/* BOTH GAMES | game > enemies > severed arms > severed_arms_take_hit.c */
/* The pair of severed arms (enemy type 59): what a hit does to them.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "severed_arms.h"
#include "ver.h"
#include "g_mutant_actions.h"
#include "enums/act_severed_arms.h"
#include "enums/actor_type.h"

void Enemy_StartReactionTimerAtStep(Thing *t, s32 step);

/* Answers a hit on the arms.

   What the player sees: the arms are struck; a held character is freed; the arms flinch and draw back, or die.
   When the game runs it: from SeveredArms_Update, on a frame in which the arms were hit.
   In: t, the arms; unused is not read. Out: 1 always.
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
s32 SeveredArms_TakeHit(Thing *t, s32 unused) {
    DrawObjFull *attacker;
    u8 death;

    /* Who hit them. If the arms had just touched someone (grabAnswer 1: the touch code sets it when their attack has
       just touched someone), that touch is off, and a player or partner who hit them is told the grab is broken
       (answer 6). */
    attacker = Enemy_FindAttacker(t);
    t->partner = attacker;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (attacker != NULL && (attacker->type == ACTOR_TYPE_PLAYER || attacker->type == ACTOR_TYPE_NPC)) {
            ((Thing *)attacker)->grabAnswer = 6;
        }
    }
    /* Which side the hit came from: 1 when the attacker is more than a quarter turn away from straight ahead of the
       arms (behind them); 0 when in front. */
    if (attacker != NULL) {
        t->hitWhere = (((Geom_HeadingTo(t->pos, attacker->pos) - t->rot[1]) & 0xFFFFU) + 0x4000 & 0xFFFFU) >> 15;
    } else {
        t->hitWhere = 0;
    }
    gHitEffects[t->hitKind](t, 0x3B); /* the effect for this kind of hit, on an enemy of type 59 (0x3B) */
    /* Take the damage off their health. "death" is 1 when this hit killed them. */
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C(attacker); /* clear a frame count of the attacker's (unkD2C, not named yet) */
    }
    death = Enemy_ApplyHitDamage(t, attacker, 1000);
    if (death == 2) {
        death = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    /* the arms' hit sound: 48 or 49, at random */
    request_spatial_actor_sound_bank12(t, (s32)random_number(1) % 2 + 48, 0);
    /* While attacking: stop touching anyone (contact off). */
    if (t->act[0] == SEVERED_ARMS_ACT_RUN_ATTACK_ACTION) {
        t->contactFlags |= 1;
        switch (t->act[1]) {
        case 1:
            /* Before letting go (pieces 0 to 4 of the grab): free the victim (answer 6 to both), (online) report the
               hit, then die or flinch. */
            if (t->act[2] < 5) {
                if (t->found != NULL) {
                    ((Thing *)t->found)->grabAnswer = 6;
                    t->grabAnswer = 6;
                }
                Net_ReportHit((DrawObjFull *)t);
                if (death) {
                    SeveredArms_StartDeadAction(t);
                } else {
                    SeveredArms_StartHurtAction(t);
                }
            /* Already letting go: die, or just shake from the blow. */
            } else if (death) {
                SeveredArms_StartDeadAction(t);
            } else {
                /* gSeveredArmsShakes: the arms' list of shakes; one pair is picked at random. */
                Knockback_StartRandomPair(
                    gSeveredArmsShakes, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
            }
            break;
        default:
            if (death) {
                SeveredArms_StartDeadAction(t);
            } else {
                SeveredArms_StartHurtAction(t);
            }
            break;
        }
    /* Already hurt or dead: just shake from the blow. Waiting: die or flinch. */
    } else if (t->act[0] == SEVERED_ARMS_ACT_HURT) {
        Knockback_StartRandomPair(
            gSeveredArmsShakes, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
    } else if (t->act[0] == 4) {
        Knockback_StartRandomPair(
            gSeveredArmsShakes, (Knock *)((SeveredArmsKnocks *)t)->hitSlots);
    } else if (death) {
        SeveredArms_StartDeadAction(t);
    } else {
        SeveredArms_StartHurtAction(t);
    }
    /* Killed: start the timer for what follows a death, and write "dead" in the room's record of this enemy. */
    if (death == 1) {
        Enemy_StartReactionTimerAtStep(t, 0);
        gEnemySets[t->set].dead = 1;
    }
    return 1;
}

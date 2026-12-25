/* FILE 1 ONLY | game > not sorted yet > func_005E30B0_f1.c */
/* File 1's alpha hunter: the step that puts it back to its start, and its answer to a hit.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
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
#include "task.h"
#include "alpha_hunter_actions.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "func_005E30B0_f1_decls.h"
#include "enums/actor_type.h"

/* The halfword at 0x3E of an enemy set.
   Written this way so it rebuilds the original exactly; the game plays the same. match: at its own symbol; as a cast
   of EnemySet's bytes the offset goes into the store instead of the address. */
typedef struct {
    s16 v;
    u8 pad2[0x5E];
} EnemySetHalf3E;
extern EnemySetHalf3E D_0071A06E[];
void Nav_GetNodePos(f32 *route, u8 node);

/* On its first step resets an enemy with its first motion: white, on the route node nearest to it, its enemy set's
   bytes set again, the others told; then starts action 7 step 3. No caller or table naming it was found in File 1's
   code (File 2's copy is in enemies/alpha_hunter/alpha_hunter_f2.c).
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: `switch (act[2]) { default:
   return; case 0: ... }` gives the original's early-return layout (branch over a jump with the epilogue load in its
   delay slot).
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_ResetStep(Thing *t) {
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        gEnemySets[t->set].unk23[1] = gEnemySets[t->set].unk43[0];
        D_0071A06E[t->set].v = gEnemySets[t->set].startDelay % 8;
        AlphaHunter_ChangeMotionNoBlend(t, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        FIELD(t, u8, VER(0xC2B, 0xC48)) = 0;
        Nav_GetNodePos(t->goalPos, flGetHierarchySI(t->pos, -1));
        Enemy_SendChangedMessage(t, 0x1E);
        t->color[2] = 0xFF;
        t->color[1] = 0xFF;
        t->color[0] = 0xFF;
        t->color[3] = 0xFF;
        t->act[0] = 7;
        t->act[1] = 3;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}

/* Answers a hit on the alpha hunter: notes the attacker and the side the hit came from (turning round first when it
   was in motion 0x1C and high enough), plays the hit effect, applies the damage and starts a hurt, strong hurt, down
   or knockback by its action. On a kill it marks its enemy set dead. Returns 1. AlphaHunter_Update calls it every
   frame the alpha hunter has a hit to answer.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 AlphaHunter_TakeHit(Thing *t) {
    Thing *src;
    s32 resp;
    s16 ang;
    u8 sub;

    src = Enemy_FindAttacker(t);
    t->partner = src;
    if (t->grabAnswer == 1) {
        t->grabAnswer = 0;
        if (src != NULL && (src->type == ACTOR_TYPE_PLAYER || src->type == ACTOR_TYPE_NPC)) {
            src->grabAnswer = 6;
        }
    }
    if (src != NULL) {
        ang = Geom_HeadingTo(t->pos, src->pos);
        t->hitWhere = (u32)(ang - t->rot[1] + 0x4000) >> 15;
        if (t->motion == 0x1C && !(t->motionTracks[0].frame < 18.0f)) {
            t->rot[1] += (s16)0x8000;
            t->hitWhere ^= 1;
            flmatInit33((f32 *)((FlBone **)((Slot1468 *)t->model)->blockTable)[1]->local);
        }
    } else {
        t->hitWhere = 0;
    }
    gHitEffects[t->hitKind](t, 0x16);
    if (t->damage > 0) {
        Player_ClearFrameCounterD2C((DrawObjFull *)src);
    }
    resp = (u8)Enemy_ApplyHitDamage(t, src, 1000);
    if (resp == 2) {
        resp = 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == 2) {
        if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
        } else {
            AlphaHunter_StartHurt(t);
        }
    } else if (t->act[0] == 3) {
        if (AlphaHunter_IsInStrongHurt(t)) {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
        } else if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
        } else {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
        }
    } else if (t->act[0] == 4) {
        if (AlphaHunter_IsDead(t)) {
            if ((u8)resp == 1) {
                AlphaHunter_StartDown(t);
            } else {
                Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
            }
        } else if (AlphaHunter_IsGettingUpLate(t)) {
            if (resp != 0) {
                AlphaHunter_StartStrongHurt(t);
            } else if (t->hitStrength == 1 || t->hitStrength == 2) {
                AlphaHunter_StartHurt(t);
            } else {
                Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
            }
        } else if (resp != 0) {
            AlphaHunter_StartDown(t);
        } else if (t->hitStrength == 2) {
            AlphaHunter_StartDown(t);
        } else {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
        }
    } else if (resp != 0) {
        AlphaHunter_StartStrongHurt(t);
    } else {
        AlphaHunter_StartHurt(t);
    }
    if ((u8)resp == 1) {
        if (gEnemySets[t->set].respawn == 1) {
            sub = 4;
        } else if (t->posture == 1) {
            sub = 2;
        } else {
            sub = 0;
        }
        Enemy_StartReactionTimerAtStep(t, sub);
        gEnemySets[t->set].dead = 1;
    }
    return 1;
}

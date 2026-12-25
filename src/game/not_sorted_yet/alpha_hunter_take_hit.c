/* BOTH GAMES | game > not sorted yet > alpha_hunter_take_hit.c */
/* Answers a hit on the alpha hunter: notes the attacker and the side the hit came from (turning round first when
   it was in motion 0x1C and high enough), plays the hit effect, applies the damage and starts a hurt, strong hurt,
   down or knockback by its action. */

#include "alpha_hunter_take_hit_decls.h"

/* Answers a hit on the alpha hunter: notes the attacker and the side the hit came from (turning round first when it
   was in motion 0x1C and high enough), plays the hit effect, applies the damage and starts a hurt, strong hurt, down
   or knockback by its action. On a kill it marks its enemy set dead. Returns 1. AlphaHunter_Update calls it every
   frame the alpha hunter has a hit to answer.
   Name: worked out from what it does.
   Games: Both games.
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
#ifdef VERSION_F2
        t->hitWhere = (u32)(u16)((u16)(ang - t->rot[1]) + 0x4000) >> 15;
#else
        t->hitWhere = (u32)(ang - t->rot[1] + 0x4000) >> 15;
#endif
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
            VER(AlphaHunter_StartHurt, AlphaHunter_StartHurtF2)(t);
        }
    } else if (t->act[0] == 3) {
        if (AlphaHunter_IsInStrongHurt(t)) {
            Knockback_StartRandomPair(D_0023AB40, (struct Knock *)gHunterWork);
        } else if (resp != 0) {
            AlphaHunter_StartStrongHurt(t);
#ifdef VERSION_F2
        } else if (AlphaHunter_IsStrongerHit(t)) {
            VER(AlphaHunter_StartHurt, AlphaHunter_StartHurtF2)(t);
#endif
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
                VER(AlphaHunter_StartHurt, AlphaHunter_StartHurtF2)(t);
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
        VER(AlphaHunter_StartHurt, AlphaHunter_StartHurtF2)(t);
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
#ifdef VERSION_F2
        if (t->unk4 == 1 && t->params[0] != 0) {
            EvFlag_PutAsOurs(t->params[0], 1);
        }
#endif
    }
    return 1;
}

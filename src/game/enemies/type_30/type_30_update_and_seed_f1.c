/* FILE 1 ONLY | game > enemies > type 30 > type_30_update_and_seed_f1.c */
/* Enemy type 30, not identified. */

#include "common.h"
#include "enemy_knock.h"
#include "thing.h"
#include "gamedecl.h"
#include "capcom/objhead.h"
#include "game_enemies_type_30_decls.h"
#include "enemy_splash.h"
#include "giant_bee.h"
#include "actord.h"
#include "enums/act_type_30.h"



void Char_RotatedDisplacement(Thing *t);
void Enemy30_SetStepTimers(Thing *t);

/* The enemy's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of its
   current action, moves it and tells the others what it did.
   File 1 only. */
void Enemy30_Update(Thing *t) {
    s32 result;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    Enemy_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0) {
        result = Enemy30_OnHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                Enemy30_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture;
    D_006DACB0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t);
    }
    Enemy_RunKnockbacks(t, D_006DAD40, t->unkCD8);
    Enemy_SendChangedMessage(t, t->tellOthers);
}

/* Picks act[3], the variant of the current action and step: at random for action 1 step 6 and action 4 steps 3 and 7,
   by the distance to its target for action 2 step 0, or bytes 0xD0C and 0xD0D packed into one for action 2 step 1.
   File 1 only. */
void seed_actor_variant(Thing *t) {
    if (t->act[0] == 1) {
        switch (t->act[1]) {
        case 6:
            t->act[3] = random_number(1) & 1;
            break;
        }
    } else if (t->act[0] == TYPE_30_ACT_ATTACK) {
        if (t->act[1] == 0) {
            if (t->targetDist < 100.0f) {
                t->act[3] = 0;
            } else if (t->targetDist < 200.0f) {
                t->act[3] = 1;
            } else {
                t->act[3] = 2;
            }
        } else if (t->act[1] == 1) {
            t->act[3] = ((t->pushB.unk2[0] & 0xF) << 4) | (t->pushB.unk2[1] & 0xF);
        }
    } else if (t->act[0] == TYPE_30_ACT_DIE) {
        if (t->act[1] == 3 || t->act[1] == 7) {
            t->act[3] = random_number(1) & 7;
        }
    }
}

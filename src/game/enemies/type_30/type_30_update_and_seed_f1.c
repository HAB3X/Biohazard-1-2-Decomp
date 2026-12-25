/* FILE 1 ONLY | game > enemies > type 30 > type_30_update_and_seed_f1.c */
/* Enemy type 30, File 1: its frame update, and choosing the variant of a new step.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 1 only.
   Versions: Japanese. */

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



/* Functions from other files. */
void Char_RotatedDisplacement(Thing *t);
void Enemy30_SetStepTimers(Thing *t);

/* Enemy type 30's whole frame. It runs once a frame for each such enemy in the room.

   In order: remember where it was, reset this frame's flags, look at its target, let a knock-down wear off, take any
   hit, run its current action, let the animation move it, run any knock-backs, and tell the other players' machines
   what changed. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_Update(Thing *t) {
    s32 result;

    /* Remember last frame's position and angles. */
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    /* This frame's flags start afresh: 0x14 is "nothing can hit it" (4) and flag 0x10 (not known yet). */
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0; /* nothing to tell the others yet */
    t->enemyFlags &= ~0x100; /* enemy flag 0x100 off (not known yet) */
    Enemy_UpdateTargetRelation(t, t->target); /* the distance and angle to its target */
    Enemy_DecayKnockDown(t); /* being worn down wears off over time */
    /* A hit landed: take it. The answer is 1 when its timers must be set again, 2 or more for other changes. */
    if (t->hitPending != 0) {
        result = Enemy30_OnHit(t) & 0xFF;
        if (result != 0) {
            if (result == 1) {
                Enemy30_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    /* When it has no health left, partners ignore it. */
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    t->unkC29 = t->posture; /* remember its posture (not known yet what for) */
    gEnemy30Actions[t->act[0]](t); /* run its current action (the table is in step_tables_f1.c) */
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t); /* let the animation move it */
    }
    Enemy_RunKnockbacks(t, D_006DAD40, t->unkCD8); /* pushes from hits and from others */
    Enemy_SendChangedMessage(t, t->tellOthers); /* tell the other players' machines what changed (0 sends nothing) */
}

/* Choose act[3], the variant of the step that is starting:
    action 1, step 6 (the chase): which side it weaves to first, at random;
    action 2, step 0 (the leap): how far the target is: 0 under 100 game units, 1 under 200, 2 farther;
    action 2, step 1 (the hold): the player it holds and the point on that player, four bits each;
    action 4, steps 3 and 7 (dead): one of eight at random.

   When the game runs it: as each step starts, from Enemy30_SetStepTimers. In: t, the enemy. Out: nothing.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese. */
void Enemy30_PickActionDetail(Thing *t) {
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

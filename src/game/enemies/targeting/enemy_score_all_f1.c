/* FILE 1 ONLY | game > enemies > targeting > enemy_score_all_f1.c */
/* How an enemy of File 1 scores every target. */

#include "common.h"
#include "enemy_motion.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_score_all_f1_decls.h"


/* Gives the enemy a score for every player and other character it could go for, from how far each is and whether
   it can see them, and keeps the scores for its choice of target. While it holds on to one player (enemy flag 0x20,
   for targetHoldFrames frames) that player alone gets the full score and nobody is measured. */
void Enemy_ScoreAll(Thing *t, f32 c, u32 a, f32 d, s32 b) {
    s8 i;
    s8 j;
    Mat44 boneMtx;
    f32 bonePos[3];
    DrawObjFull *p;

    if ((u8)t->scripted == 1 || a == 0) {
        return;
    }
    if (t->enemyFlags & 0x20) {
        if (--t->targetHoldFrames >= 0) {
            for (i = 0; i < 4; i++) {
                t->interest[0][i] = 0;
            }
            for (i = 0; i < 10; i++) {
                t->interest[1][i] = 0;
            }
            t->interest[0][t->targetIndex & 3] = 0x1FFF;
            if (--t->nearSwitchWait < 0) {
                t->nearSwitchWait = 0;
            }
            return;
        }
        t->enemyFlags &= ~0x20;
        t->targetHoldFrames = 0;
    }
    t->nearSwitchWait = 0;
    boneMtx = *((Mat44 **)((u8 *)t->model + 0x820))[(u8)b];
    bonePos[0] = boneMtx.m[3][0];
    D_0023BF08 = -1;
    bonePos[1] = boneMtx.m[3][1];
    bonePos[2] = boneMtx.m[3][2];
    D_0023BF04 = 0x7FFF;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 10; j++) {
            D_0070F540[i][j] = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        p = &gPlayers[i];
        if (Char_IsOutOfGame(p, 0) || p->motionKind == 10 || (p->status & 8)) {
            t->interest[0][i] = 0;
        } else if (p->room != t->room || p->visible == 0) {
            if ((u8)t->always != 0) {
                Enemy_DecayInterest(t, (u32)Enemy_MeasurePlayerDistance(t, i), t->unkC8A, 0, i);
            } else {
                t->interest[0][i] = 0;
            }
        } else {
            Enemy_ScoreTargetInView(t, (Thing *)p, c, a, d, bonePos, 0, i);
        }
    }
    if ((u8)t->targetChoice != 0) {
        for (i = 0; i < 10; i++) {
            p = (DrawObjFull *)&gNpcPool[i];
            if (p->active == 0 || (p->status & 0x80)) {
                t->interest[1][i] = 0;
            } else if (p->room != t->room || p->visible == 0) {
                if ((u8)t->always != 0) {
                    Enemy_DecayInterest(t, (u32)Enemy_MeasureNpcDistance(t, i), t->unkC8A, 1, i);
                } else {
                    t->interest[1][i] = 0;
                }
            } else {
                if (Char_IsOutOfGame(p, 0)) {
                    return;
                }
                Enemy_ScoreTargetInView(t, (Thing *)p, c, a, d, bonePos, 1, i);
            }
        }
    }
}

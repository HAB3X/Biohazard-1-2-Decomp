/* FILE 2 ONLY | include > enemy_run_knockbacks_f2.h */
#ifndef ENEMY_RUN_KNOCKBACKS_F2_H
#define ENEMY_RUN_KNOCKBACKS_F2_H

#include "common.h"
#include "vu0.h"

/* How far a part tips, and in how many frames it comes back. */
typedef struct {
    s16 x;
    s16 z;
    s16 frames;
} KnockbackDef;

/* A knockback that runs. */
typedef struct {
    s16 v[2];           /* 0x00 */
    u8 unk4[4];
    s16 d[2];           /* 0x08 */
    u8 unkC[4];
    u8 state;           /* 0x10 */
    u8 part;            /* 0x11 */
    u8 timer;           /* 0x12 */
    u8 unk13;
} KnockbackNow;

/* An enemy, as far as where a blow came from. */
typedef struct {
    u8 unk0[0x50];
    f32 mtx[16];        /* 0x50 */
    u8 unk90[0x12C-0x90];
    f32 dir[4];         /* 0x12C */
} KnockedEnemy;

extern u8 gFrameStep;

f32 flAbs(f32);
void Model_SetPartRotation();

void Enemy_RunKnockbacks(KnockedEnemy *t, KnockbackDef *defs, KnockbackNow *ks);

#endif

/* FILE 2 ONLY | include > enemy_score_all_f2.h */
#ifndef ENEMY_SCORE_ALL_F2_H
#define ENEMY_SCORE_ALL_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "parts_model_f2.h"

/* An enemy, as far as how much it wants each of the others. */
typedef struct {
    u8 unk0[0xBBC];
    u8 how;             /* 0xBBC */
    u8 unkBBD[0xC00 - 0xBBD];
    s16 players[10];    /* 0xC00 */
    s16 npcs[10];       /* 0xC14 */
    s16 rivals[10];     /* 0xC28 */
    u8 unkC3C[0xC43 - 0xC3C];
    u8 who;             /* 0xC43 */
    u8 unkC44[0xC4E - 0xC44];
    s16 hold;           /* 0xC4E */
    s16 nearSwitchWait; /* 0xC50: frames before it may switch to a player right beside it */
    u8 unkC52[0xCB0 - 0xC52];
    u32 flags;          /* 0xCB0 */
} EnemyWants;

/* An enemy's interest numbers: a row of ten for each kind of target (players, partners, enemies). */
typedef struct {
    u8 pad0[0xC00];
    s16 value[3][10];  /* 0xC00 */
} ScoreTable;

extern u32 D_0073C200[];    /* how fast interest fades, eight speeds */
extern s16 D_0024B160, D_0024B15C;
extern s16 D_0070F540[3][10];

void Enemy_ScoreNpcTargets(ActorF2 *o, f32 far, u32 view, f32 near, f32 *bone);
void Enemy_ScorePlayers(ActorF2 *o, u32 a, f32 c, f32 *bone, f32 d);
void Enemy_LookForRival(ActorF2 *o, f32 unused, u32 a, f32 near, f32 *bone);

void Enemy_DecayInterest(Thing *t, u32 dist, u8 kind, u8 row, u8 col);
void Enemy_ScoreAll(Thing *t, f32 sightRange, s32 viewWidth, f32 senseRange, s32 part);

#endif

/* FILE 1 ONLY | include > enemy_targeting_f1.h */
#ifndef PLAYER_CHOICE_F1_H
#define PLAYER_CHOICE_F1_H

#include "common.h"
#include "thing.h"
#include "enemy.h"
#include "object.h"

extern f32 D_0023BEE8;
extern u8 gBestTargetKind;
extern u8 gBestTargetIndex;
extern u8 D_0023BEF4;
extern u8 D_0023BEF8;
extern u8 D_0023BEFC;
extern u8 D_0023BF00;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern u8 gPlayers[][0x10E0];
extern s16 gInterestBonusByMotion[];
extern u16 D_006FB590[];
extern EnemySet gEnemySets[];

s32 Enemy_CanTargetPlayer(DrawObjFull *a, s16 idx);
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
u8 Enemy_IsHiddenFromPlayer(Actor *o, s8 p);
s32 Char2_IsInMotion41(DrawObjFull *o);
/* match: declared s32 here so Enemy_ScoreTargetInView casts its return through s16 before adding half of a. */
s32 Enemy_GetAngleToPoint(Actor *t, f32 x, f32 z);
void Enemy_DecayInterest(Thing *t, s32 unused, u8 divisorIdx, u8 group, u8 slot);
void Enemy_RaiseInterest(Thing *t, DrawObjFull *target, s32 dist, u8 row, u8 group, u8 slot, f32 mult);
void Enemy_PickBestPlayer(Thing *t, s16 range);
void Enemy_ScoreTargetInView(Thing *t, Thing *target, f32 c, u32 a, f32 d, f32 *bonePos, u8 group, u8 slot);

#endif

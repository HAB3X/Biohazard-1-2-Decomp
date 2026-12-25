/* BOTH GAMES | include > enemy_target_scoring.h */
#ifndef ENEMY_TARGET_SCORING_H
#define ENEMY_TARGET_SCORING_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* Scoring a target in view (Enemy_ScoreTargetInView, targeting.c): the best and worst targets found so far (their
   group, slot and health) and the interest bonus per row. */
extern u8 D_0023BEF4;
extern u8 D_0023BEF8;
extern u8 D_0023BEFC;
extern u8 D_0023BF00;
extern s16 D_0023BF04;
extern s16 D_0023BF08;
extern s16 gInterestBonusByMotion[];
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
u8 Enemy_IsHiddenFromPlayer(Actor *o, s8 p);
s32 Char2_IsInMotion41(DrawObjFull *o);
s16 Enemy_GetAngleToPoint(Actor *t, f32 x, f32 z);
void Enemy_DecayInterest(Thing *t, s32 unused, u8 divisorIdx, u8 group, u8 slot);
void Enemy_RaiseInterest(Thing *t, DrawObjFull *target, s32 dist, u8 row, u8 group, u8 slot, f32 mult);

#endif

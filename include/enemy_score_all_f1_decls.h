/* FILE 1 ONLY | include > enemy_score_all_f1_decls.h */
#ifndef ENEMY_SCORE_ALL_F1_DECLS_H
#define ENEMY_SCORE_ALL_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern s16 D_0023BF08;
extern s16 D_0023BF04;
extern s16 D_0070F540[2][10];
extern DrawObjFull gPlayers[];
extern Npc gNpcPool[];
u8 Char_IsOutOfGame(DrawObjFull *p, s32 a);
void Enemy_DecayInterest(Thing *t, u32 dist, u8 kind, u8 group, u8 slot);
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
void Enemy_ScoreTargetInView(Thing *t, Thing *target, f32 c, u32 a, f32 d, f32 *bonePos, u8 group, u8 slot);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);
#endif

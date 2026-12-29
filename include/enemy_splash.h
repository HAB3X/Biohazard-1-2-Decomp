/* BOTH GAMES | include > enemy_splash.h */
#ifndef ENEMY_SPLASH_H
#define ENEMY_SPLASH_H

#include "thing.h"
#include "object.h"
#include "vu0.h"
#include "enemy_knock.h"

void Enemy_SpawnFloorEffectAtFrame(s32 frame, Thing *t, s32 kind, s32 unused, s32 part, f32 speed);

#ifdef VERSION_F1
extern void *D_0023AB68[];
extern void *D_0023AB6C[];
extern Vec4f *D_0023AB70[];
extern void (*gGammaHunterActions[])(Thing *t);
extern KnockDef gGammaHunterKnocks[];
extern EnemySet gEnemySets[];

void Enemy_DecayKnockDown(Thing *t);
s32 GammaHunter_TakeHit(Thing *t);
void GammaHunter_SetStepTimers(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 se);
void GammaHunter_UpdateWaterFloor(Thing *t);
void GammaHunter_ApplyRootMotion(Thing *t);
void Enemy_AddToPushList(Thing *t);
void Enemy_RunKnockbacks(Thing *t, KnockDef *defs, Knock *ks);
s32 is_session_submode_1_or_2(void);
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void GammaHunter_RestartMotion(DrawObjFull *o);
void Actor_StartFollowEffect(Thing *t, s8 n);

void GammaHunter_Update(Thing *t);
void GammaHunter_Init(Thing *t);
#endif

#endif

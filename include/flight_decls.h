/* BOTH GAMES | include > flight_decls.h */
#ifndef FLIGHT_DECLS_H
#define FLIGHT_DECLS_H

#include "common.h"
#include "ver.h"
#include "enemy.h"
#include "enemy_type30.h"
#include "thing.h"
#include "object.h"

extern void *D_0023AC38[];
extern void *D_0023AC3C[];
extern ThingVec4 *D_0023AC40[];
extern u8 gEnemySetTimer[];
extern Vec3 gEnemy30JumpInStep;
extern f32 D_00239E14;
extern f32 kTwoPi;
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void flvecRotY(void *v, f32 angle);
void Enemy_ForgetTargets(Thing *t);
void Enemy30_SetStepTimers(Thing *t);
f32 Enemy_GetScale(Thing *t);
void switch_motion_with_action_blend(Thing *t, s32 motion);
void init_vertical_flight_frames(Thing *t, f32 h, f32 v);
void Enemy_SendChangedMessage(Thing *t, s32 se);
s8 Actor_AdvanceMotionTracks(Enemy *t, f32 speed);
void set_action_and_step_keeping_previous(Thing *t, s32 act, s32 step);
extern Vec3 gEnemy30JumpStep;
void Sound_StartFromBank(Enemy *t, u8 id, s32 mode);
s32 Enemy_HasTouchedCharacter(Thing *t);
extern Vec3 gEnemy30LetGoStep;
extern Vec3 gEnemy30LetGoOffset;
void Actor_SetTrackRestartMarks(Enemy *t);
s32 Char_CannotBeDisturbed(Enemy *t);
u8 Player_MashReductionThisFrame(Enemy *t);
extern Enemy *gEnemyList;
f32 flvecCalcDistance(void *a, void *b);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 scale);
void flvecApplyMat33(void *out, void *v, void *m);
void flvecApplyMat33_2(void *v, void *m);
void flvecNormalize(void *v);
f32 flArcTan2(f32 y, f32 x);
u16 Enemy_GetBearingToPlayer(Thing *t, s8 player);
extern void (*gHitEffects[])(Enemy *, u8);
void *Enemy_FindAttacker(Thing *t);
void request_spatial_actor_sound_bank12(Enemy *t, s32 sound, s32 a);
void Player_ClearFrameCounterD2C(DrawObjFull *o);
s32 Enemy_ApplyHitDamage(Thing *t, void *p, s16 lim);
void Knockback_StartRandomPair(u8 *args, void *slots);

#endif

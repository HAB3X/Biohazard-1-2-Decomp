/* BOTH GAMES | include > crow_attack_steps_f2_decls.h */
#ifndef CROW_ATTACK_STEPS_F2_DECLS_H
#define CROW_ATTACK_STEPS_F2_DECLS_H

#include "common.h"
void Crow_AttackSetUp(Thing *t);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
void Crow_ChooseNextMoveStep(Thing *t);
void Vec3_Scale(f32 *out, const f32 *v, f32 scale);

extern void (*D_0071A2C0[])(Thing *t);  /* File 2's */
void TentacleTip_MoveByRoot();

extern void *D_0023ABF8[];

extern void *D_0023ABFC[];

extern Vec4f *D_0023AC00[];

#define TIP_GONE VER(8, 0)   /* the substate of action 5 for a tip already cut off */

f32 Enemy_GetScale(Thing *t);

void TentacleTip_StartBaseMotion(Thing *t);

#define CROW_PECK_DONE(t) ((t)->enemyFlags &= ~0x2000)

void Char_GetBonePos(DrawObjFull *o, u8 b, f32 *out);

f32 Angle_Sin16();

f32 Angle_Cos16();

void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);

void spawn_actor_effect_c6_with_random_mode_count_candidate(Thing *t, s32 mode);

s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);

f32 Enemy_MeasureTargetDistance();

s16 Enemy_GetTargetAngle();

s32 TentacleTip_HandleHit(Thing *t);

void Enemy_SendChangedMessage(Thing *t, s32 a);

void Crow_StartActionF2(Thing *t, s32 act, s32 step);



#endif

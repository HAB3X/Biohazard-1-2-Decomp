/* BOTH GAMES | include > enemy_frames_and_small_tasks_f2_decls.h */
#ifndef ENEMY_FRAMES_AND_SMALL_TASKS_F2_DECLS_H
#define ENEMY_FRAMES_AND_SMALL_TASKS_F2_DECLS_H

#include "common.h"
#include "effect.h"
#include "job.h"

void SetVector(Vec3 *v, f32 x, f32 y, f32 z);
extern f32 D_00239D7C;
extern u8 gFrameStep;
void func_00551560(Thing *t);
void func_00551360(Thing *t);
extern u32 D_00718828[];
void func_00590010(Job *j, Thing *t);
void Effect_UpdateFragmentShower(Obj250L *e);
extern u8 D_0071F5AD[];
extern u8 D_0071F5C7[];
extern u8 D_0071F5D2[];
void Char_StepStruckF2();
void Effect_UpdateSimple(Obj250L *e);
void Job_FinishPose(Job *j, void *a);
extern char D_00751880[];
void func_005A36D0(Thing *t);
void Actor_BlendTracks(DrawObjFull *o, u16 layer, f32 w, f32 inv);
void Item_FollowBoneBasis(DrawObjFull *o, void *fx, s32 bone);
void Actor_RunMotionEvents(DrawObjFull *o, f32 speed);
s8 Actor_AdvanceTrackAndEvaluate(DrawObjFull *o, u16 layer, f32 speed, s32 which);
Obj250L *Effect_FindByKind(u8 id);
void Effect_UpdateThenFadeOut();
void Actor_PlayKindSound();
void func_005B29C0(Thing *t, s32 a);
s32 Char2_IsInMotion41(DrawObjFull *t);
void Job_Clear(Job *job);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

#endif

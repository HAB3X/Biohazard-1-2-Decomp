/* FILE 2 ONLY | include > player_28_f2_decls.h */
#ifndef PLAYER_28_F2_DECLS_H
#define PLAYER_28_F2_DECLS_H

#include "common.h"
#include "actord.h"

/* The step tables of four File 2 dispatchers: three in main's small data, one in game_ptr_tables_f2.c. */
extern void (*jtbl_249740[2])(Thing *t); /* Enemy12_RunAttackAction's steps */
extern void (*jtbl_2497A0[1])(Thing *t); /* func_0058D130's steps (Enemy16_StepLieDead) */
extern u32 D_00718700[];                 /* Enemy16_RunAttackAction's steps (Enemy16_StepLungeAndDive and four more) */
extern f32 gEnemySpeeds[][3];            /* per speed row (Enemy.speedRow): its three speeds */

void Enemy_SetAction(Thing *t, s32 a, s32 b);
void Enemy_ChangeAction();
void Enemy12_ReachForHead(ActorF2 *o, s32 step, f32 from, f32 to);
void Enemy_StartMotionBlended(Thing *t, s32 a);
s32 Enemy_PickTarget(Thing *t, s32 a);
void Enemy16_ChooseStep();
void Scissortail_SetAction(Thing *t, s32 act, s32 step);
void Scissortail_StartMotion(Thing *t, s32 motion);
void Enemy_ResetToIdle(Thing *t);
void Enemy41_StartMotionB(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Enemy44_ChooseStep();
void Enemy41_StartMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s32 Enemy_LookForTarget(Thing *t);
void Scissortail_PlayMotion6(Thing *o);
void Scissortail_ReactToTarget(Thing *t);
void Enemy44_StartTrackMotion(DrawObjFull *o, s32 motion, u16 track, f32 start);
extern ActorD gPlayers[];
extern s16 gCharacterCount;
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
extern u32 gWeapons[][0x11];

extern void (*jtbl_00717C48[])(Thing *t); /* Enemy13_RunDownAction's steps */
extern u8 gFrameStep;
void Effect_SpawnAboveActor();
extern void (*jtbl_249724[1])(Thing *t); /* func_00561D50's steps, in main's small data */
extern void (*jtbl_249798[2])(Thing *t); /* func_0058CFA0's steps, in main's small data */
void Enemy_ForgetTargets(Thing *t);

void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Actor_StartTrackMotionSet2(DrawObjFull *o, s32 motion, u16 layer, f32 start, f32 blend);
s32 Enemy44Part_GetMotionId(Thing *t, s32 motion, s32 layer);
extern s32 D_00750300[]; /* kind 0xF's first motion per layer for motion 2 */
extern s32 D_00750310[]; /* and kind 0x2A's */
s16 S16_ClampAbs(s16 v, s16 lim);
extern f32 D_0047092C[]; /* the room's ceiling height */

void Enemy35_StepDie();
void Enemy35_StepLieDown();

#endif

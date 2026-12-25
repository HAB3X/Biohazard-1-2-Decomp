/* FILE 2 ONLY | include > thanatos_start_and_drop_in_f2.h */
#ifndef THANATOS_START_AND_DROP_IN_F2_H
#define THANATOS_START_AND_DROP_IN_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "thanatos_work_f2.h"
#include "row_views_f2.h"
#include "options.h"
#include "effect.h"

typedef struct {
    u8 unk0;
    u8 per;
} AnimsPer;

extern u8 gFrameStep;
extern s16 gSharedLoopCounter;
extern ActorF2 *gThanatosTarget;
extern DrawObjFull gPlayers[];
extern EnemySet gEnemySets[];
extern EnemyRowByte gEnemySetsStartDelay[];
extern EnemyRowByte gEnemySetsReleased[];
extern FourFloats **D_007350EC[];
extern s32 D_00707D70[];
extern s32 D_24A320[4];
extern u32 gEventFlags[];
extern const f32 D_00707B70;
extern const f32 D_00707B74;
extern const f32 D_00707B78;
extern const f32 D_00707B7C;

void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
u8 Enemy_FindFirstPlayerInPlay();
void Mtx_SetAngles();
void Thanatos_Hide();
void Enemy_SendScenarioMessageOnce();
void Actor_ClearTrackRestartMarks();
void EvFlag_PutAsOurs(s32 id, s32 on);
void flvecApplyMat33(void *out, void *v, void *m);
void Enemy_ForgetTargets();
void Thanatos_ChooseNext();
void PlayerFlag_Put(u32 n, s32 on, u8 player);

void Thanatos_StartF2(ActorF2 *o);
void Thanatos_StepDropIn(ActorF2 *o);

#endif

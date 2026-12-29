/* FILE 2 ONLY | include > enemy_lunge_and_come_back_f2.h */
#ifndef ENEMY_LUNGE_AND_COME_BACK_F2_H
#define ENEMY_LUNGE_AND_COME_BACK_F2_H

#include "common.h"
#include "vu0.h"
#include "enemy_f2_steps.h"
#include "row_views_f2.h"
#include "effect.h"
#include "clearbytes.h"

/* A model, as far as its head. */
typedef struct {
    u8 unk0[0x854];
    BonePlace *head;
} SwarmModel;

extern u8 gFrameStep;
extern f32 D_0024928C;
extern u8 gRoomVariant[];
extern u8 gEnemySetTimer[];
extern f32 D_00715C70[];    /* the three places */
extern s32 gDogShadowDefs[];
extern FourFloats *D_00249CC0[];
extern s32 D_00249CB8[];
extern s32 D_00249CBC[];
extern Vec3 D_00715C80;    /* where the splash is */

void request_spatial_actor_sound_bank12();
u16 random_number(s32 n);
void Scissortail_StartMotion();
void Enemy_ForgetTargets();
void Mtx_SetAngles(s32 rx, s32 ry, s32 rz, Mat44 *m);
void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start, f32 blend);
void Attack_StartFromList();
u8 *Epp_LookUpRespawnPoint();
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Crow_StartActionF2();
void Enemy_EnterActionStep();
void Enemy34_SetAction();
void Dog_StraightenUpperBody();
void Dog_StartStepTimers();
void Dog_StartSetupMotion();
void Scissortail_ReactToTarget();
void Enemy_UpdatePlayerInterest(Thing *t, f32 c, s32 a, f32 d, s32 b);
void Actor_PlayOrContinueMotion();
void Effect_SpawnScaled(s32, void *, f32 *, s32, f32);

void Enemy_StartLurking(ActorF2 *o);
void Enemy_StepLungeOut(ActorF2 *o);
void Crow_StepFadeAndReturn(ActorF2 *o);
void Enemy49_StepFadeAndReturn(ActorF2 *o);
void Scissortail_StepFlyBack(ActorF2 *o);
void Dog_StartF2(ActorF2 *o);

#endif

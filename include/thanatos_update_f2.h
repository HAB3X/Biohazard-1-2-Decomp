/* FILE 2 ONLY | include > thanatos_update_f2.h */
#ifndef THANATOS_UPDATE_F2_H
#define THANATOS_UPDATE_F2_H

#include "common.h"
#include "thing.h"
#include "row_views_f2.h"

extern u8 gThanatosMoved;            /* 1 when he is not where he was last frame */
extern u8 gThanatosUseMotionStep;    /* 1 moves him by his motion's step this frame */
extern Thing *D_0024B298;            /* his target */
extern FourFloats **D_007350EC[];
extern void (*D_0074DA60[])(Thing *);

f32 Enemy_GetPlayerDistance(Thing *t, s8 p);
void Enemy_UpdatePlayerInterest(Thing *, f32, s32, f32, s32);
s32 Thanatos_TakeHitB(Thing *t);
void Enemy_DecayKnockDown(Thing *t);
void Enemy_SpawnEffect80OnBody(Thing *t);
void Actor_MoveByMotionStep();
void Char_RotatedDisplacement();
void *memset(void *, s32, u32);
void request_spatial_actor_sound_bank12();
void Thanatos_TurnHeadToTarget(Thing *t, u8 mode);
void Thanatos_StepRampValue(Thing *t);
void Enemy_AddToHittableList(Thing *t);
void Scr_StepNodeAnglePair();
void Actor_StepCameraSequence(Thing *t);
void Enemy_SendChangedMessage(Thing *t, s32 se);

void Thanatos_UpdateScripted(Thing *t);

#endif

/* FILE 2 ONLY | include > thanatos_update_f2.h */
#ifndef THANATOS_UPDATE_F2_H
#define THANATOS_UPDATE_F2_H

#include "common.h"
#include "thing.h"
#include "actor_f2.h"
#include "row_views_f2.h"

/* Thanatos, as far as two timers. */
typedef struct {
    u8 unk0[0xD60];
    s16 unkD60;
    s16 unkD62;
} ThanatosTimers;

extern u8 D_0024B280, D_0024B284;
extern ActorF2 *D_0024B298;
extern FourFloats **D_007350EC[];
extern void (*D_0074DA60[])(ActorF2 *);

f32 Enemy_GetPlayerDistance();
void Enemy_UpdatePlayerInterest(Thing *, f32, s32, f32, s32);
void Enemy_SpawnEffect80OnBody();
s32 Thanatos_TakeHitB();
void Enemy_DecayKnockDown();
void Actor_MoveByMotionStep();
void Char_RotatedDisplacement();
void *memset();
void Thanatos_TurnHeadToTarget();
void enqueue_work_pointer_with_tags2_7();
void Enemy_SendChangedMessage();
void request_spatial_actor_sound_bank12();
void Thanatos_StepRampValue();
void Scr_StepNodeAnglePair();
void Actor_StepCameraSequence();

void Thanatos_UpdateB(ActorF2 *o);

#endif

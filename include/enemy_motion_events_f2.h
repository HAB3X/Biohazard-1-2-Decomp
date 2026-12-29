/* FILE 2 ONLY | include > enemy_motion_events_f2.h */
#ifndef ENEMY_MOTION_EVENTS_F2_H
#define ENEMY_MOTION_EVENTS_F2_H

/* The per-kind events run with the enemy and its animation speed. */
#include "motionm.h"
#include "thing.h"

typedef struct CharActor CharActor;
typedef void (*EnemyMotionEvent)(Thing *t, f32 speed);

void Licker_PlayMotionEventsF2(MotionActor *t, f32 speed);
void func_00664A90(Thing *t, f32 speed);
void Dog_PlayMotionEventsF2(MotionActor *t, f32 speed);
void Rat_PlayMotionEvents(Thing *t, f32 speed);
void Crow_PlayMotionEvents(MotionActor *t, f32 speed);
void GiantBee_PlayMotionEventsF2(MotionActor *t, f32 speed);
void GiantSpider_PlayMotionEvents(MotionActor *t, f32 speed);
void Enemy12_PlayMotionEvents(MotionActor *t, f32 speed);
void Enemy13_PlayMotionEvents(Thing *t, f32 speed);
void Enemy16_PlayMotionEvents(MotionActor *t, f32 speed);
void func_0065BE00(MotionActor *t, f32 speed);
void QueenLeech_PlayMotionEvents(MotionActor *t, f32 speed);
void RegisLicker_PlayMotionEvents(MotionActor *t, f32 speed);
void AlphaHunter_PlayMotionEventsF2(MotionActor *t, f32 speed);
void GammaHunter_PlayMotionEvents(Thing *t, f32 speed);
void func_0065B730(MotionActor *t, f32 speed);
void Enemy30_PlayMotionEvents(MotionActor *t, f32 speed);
void Enemy32_PlayMotionEvents(MotionActor *t, f32 speed);
void MotionEvents_00697BA0(MotionActor *t, f32 speed);
void Enemy_PlayWaitMotionSounds(Thing *t, f32 speed);
void Enemy35_PlayMotionEvents(Thing *t, f32 speed);
void Scissortail_PlayMotionEventsF2(MotionActor *t, f32 speed);
void Enemy41_PlayMotionEventsF2(MotionActor *t, f32 speed);
void Thanatos_PlayMotionEvents(Thing *t, f32 speed);
void Enemy44_PlayMotionEvents(CharActor *t, f32 speed);
void Enemy45_PlayMotionEvents(Thing *t, f32 speed);
void Enemy48_PlayMotionEvents(Thing *t, f32 speed);
void Enemy49_PlayMotionEvents(MotionActor *t, f32 speed);
void TentacleTip_PlayMotionEvents(Thing *t, f32 speed);
void SeveredArms_PlayMotionEvents(Thing *t, f32 speed);
void func_0065C450(MotionActor *t, f32 speed);

#endif

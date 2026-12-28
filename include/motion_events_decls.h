/* BOTH GAMES | include > motion_events_decls.h */
#ifndef MOTION_EVENTS_DECLS_H
#define MOTION_EVENTS_DECLS_H

#include "common.h"

/* A sound that an enemy makes on land ([0]) and in the water ([1]). */
typedef struct {
    s32 v[2];
} MotionSoundPair;

void MotionEvents_Set2(DrawObjFull *o, f32 speed);
void MotionEvents_Set5(DrawObjFull *o, f32 speed);
void MotionEvents_Set6(DrawObjFull *o, f32 speed);
void MotionEvents_Set7(DrawObjFull *o, f32 speed);
void MotionEvents_Set8(DrawObjFull *o, f32 speed);
/* Item motions' timed events (sounds and effects at frames), by the motion (unk212) and the
second motion (unk1F2). */
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void request_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 unused, s32 se, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep0(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void request_bank13_sound_on_frame(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void door_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void request_bank2_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void MotEvent_SpawnEffect41(s32 frame, DrawObjFull *o, s32 a, f32 speed);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Task_MoveItemAlongKeyCurves();
#ifdef VERSION_F2
s32 Door_ChooseSoundCode(u8 sel, u8 slot);
#endif
typedef struct {
    u32 flags;
    u8 unk4[0x40];
} MotWeapon;
extern MotWeapon gWeapons[];

extern MotionSoundPair D_0023AC08;  /* 0, 16 */
extern MotionSoundPair D_0023AC10;  /* 2, 15 */
extern MotionSoundPair D_0023AC18;  /* 10, 15 */
void Enemy_PlaySoundAtFrame(s32 frame, DrawObjFull *o, s32 sound, s32 range, f32 speed);
#endif

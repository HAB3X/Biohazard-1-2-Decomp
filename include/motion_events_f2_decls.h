/* FILE 2 ONLY | include > motion_events_f2_decls.h */
#ifndef MOTION_EVENTS_F2_DECLS_H
#define MOTION_EVENTS_F2_DECLS_H

#include "common.h"

void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 a, s32 b, f32 speed);
void request_bank2_sound_on_frame_crossing(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void MotEvent_SpawnEffect41(s32 frame, DrawObjFull *o, s32 a, f32 speed);
void Actor_RandomSoundAtFrame(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);

#endif

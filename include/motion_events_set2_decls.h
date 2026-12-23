/* BOTH GAMES | include > motion_events_set2_decls.h */
#ifndef MOTION_EVENTS_SET2_DECLS_H
#define MOTION_EVENTS_SET2_DECLS_H

#include "common.h"

void MotEvent_Effect(s32 frame, DrawObjFull *o, s32 a, s32 b, s32 c, f32 speed);
void MotEvent_Footstep(s32 frame, DrawObjFull *o, s32 se, f32 speed);
void MotEvent_Sound(s32 frame, DrawObjFull *o, s32 n, s32 base, f32 speed);
void MotEvent_Attack(s32 frame, DrawObjFull *o, s32 what, s32 b, f32 speed);

#endif

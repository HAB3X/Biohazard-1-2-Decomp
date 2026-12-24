/* FILE 2 ONLY | include > struck_f2.h */
#ifndef STRUCK_F2_H
#define STRUCK_F2_H

#include "common.h"
#include "object.h"
#include "motion_ref.h"

extern f32 D_00397214[];

s16 Geom_HeadingTo(const f32 *a, const f32 *b);
f32 func_0068B270(u8 idx);
f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void or_primary_motion_track_flags_82(DrawObjFull *o);

void Char_StartMotionRef(DrawObjFull *o, f32 start, f32 blend, MotRef *ref);

#endif

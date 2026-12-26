/* BOTH GAMES | include > ball_in_cone.h */
#ifndef BALL_IN_CONE_H
#define BALL_IN_CONE_H

#include "common.h"
#include "vu0.h"

f32 flArcTan2(f32 y, f32 x);
f32 Math_SafeSqrt(f32 x);
f32 flAbs(f32 x);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void Vec3_Scale(f32 *out, const f32 *v, f32 scale);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);

s32 Hit_FindBallInCone(f32 radius, const f32 *center, const f32 *from, f32 *aim, f32 range, f32 width, f32 *out);

#endif

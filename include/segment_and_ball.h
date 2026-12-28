/* BOTH GAMES | include > segment_and_ball.h */
#ifndef SEGMENT_AND_BALL_H
#define SEGMENT_AND_BALL_H

#include "common.h"

void PointToPoint(f32 *out, const f32 *a, const f32 *b);
f32 Math_SafeSqrt(f32 x);
f32 flvecInnerProduct(const void *a, const void *b);
f32 flvecCalcDistance(const void *a, const void *b);
void find_nearest_point_on_line_3d(const f32 *a, const f32 *b, const f32 *p, f32 *out);
/* match: the scale stands between, as here, when the calls load their arguments. */
void Vec3_AddScaledDirection(const f32 *dir, const f32 *p, f32 s, f32 *out);

s32 Hit_FindPointOnBall(f32 radius, const f32 *from, const f32 *to, const f32 *center, f32 *out, f32 margin);

#endif

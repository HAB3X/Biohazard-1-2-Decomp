/* FILE 1 ONLY | include > hit_sweep_f1.h */
#ifndef HIT_SWEEP_F1_H
#define HIT_SWEEP_F1_H

/* The way of a swing or a shot through the room's targets. */

#include "common.h"
#include "hit_sweep_types.h"

s32 Hit_SweepBall(f32 radius, HitSweep *h, Vec3 *from, Vec3 *to);
#ifdef VERSION_F2
s32 Hit_SweepAngle(f32 openA, f32 openB, HitSweep *h, Vec3 *from, Vec3 *aim);
#else
s32 Hit_SweepAngle(f32 openA, f32 openB, HitSweep *h, Vec3 *from, s32 aim);
#endif
s32 Hit_SweepLine(f32 radius, HitSweep *h, Vec3 *from, Vec3 *to, Vec3 *outPos);

#endif

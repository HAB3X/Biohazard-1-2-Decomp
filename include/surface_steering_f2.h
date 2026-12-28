/* FILE 2 ONLY | include > surface_steering_f2.h */
#ifndef SURFACE_STEERING_F2_H
#define SURFACE_STEERING_F2_H

#include "common.h"
#include "actor_f2.h"
#include "row_views_f2.h"
#include "thing.h"
#include "surface_walker.h"

extern EnemyRowByte D_0071A069[];

f32 flvecCalcLength(const void *v);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
void Vec3_Add();
s32 Grid_ShortenSegment();
s16 heading_to_target_aligned();
s16 S16_ClampAbs(s16 v, s16 lim);
s16 Licker_GetHeadingToPoint();

void Scissortail_SteerOffSurface(ActorF2 *o);
s8 Licker_SteerOffSurface(Thing *t);

#endif

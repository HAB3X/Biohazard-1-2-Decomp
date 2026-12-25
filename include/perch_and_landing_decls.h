/* BOTH GAMES | include > perch_and_landing_decls.h */
#ifndef PERCH_AND_LANDING_DECLS_H
#define PERCH_AND_LANDING_DECLS_H

#include "common.h"
#include "thing.h"

extern f32 D_0047092C[];
s8 Nav_NeighbourToward(f32 *out, const f32 *pos, s8 from, s32 limit, s8 group, s16 ang);
s32 probe_variant_e_forward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length);
void Vec3_Scale(f32 *out, const f32 *v, f32 s);
f32 Math_SafeSqrt(f32 x);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
#endif

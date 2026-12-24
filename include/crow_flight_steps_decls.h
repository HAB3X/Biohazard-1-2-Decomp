/* BOTH GAMES | include > crow_flight_steps_decls.h */
#ifndef CROW_FLIGHT_STEPS_DECLS_H
#define CROW_FLIGHT_STEPS_DECLS_H

#include "common.h"
#include "thing.h"

extern void *D_0023AC6C[];
extern Vec4f **D_006F4C94[];
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
extern f32 D_0047092C[];
void Crow_ChooseAction(Thing *t);
s32 probe_variant_e_forward(DrawObjFull *o, f32 *normal, f32 *hit, s16 yawOffset, f32 length);
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void spawn_actor_effect_c6_with_random_mode_count_candidate(Thing *t, s32 mode);
f32 Crow_FindFloorBelow(DrawObjFull *o);
s32 Enemy_HasTouchedCharacter(Thing *t);
void SetVector(Vec3 *v, f32 x, f32 y, f32 z);
extern u8 gFrameStep;
void PointToPoint(f32 *out, f32 *a, f32 *b);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
void Geom_PitchAndHeadingTo(s16 *ang, const f32 *from, const f32 *to);

#endif

/* BOTH GAMES | include > zone_proxy_and_fixed_pose_decls.h */
#ifndef ZONE_PROXY_AND_FIXED_POSE_DECLS_H
#define ZONE_PROXY_AND_FIXED_POSE_DECLS_H

#include "common.h"
#include "effect.h"

extern f32 D_00239D58;
extern f32 D_00239D74;
extern f32 D_00239D78;
extern f32 D_00239D18;
extern s8 D_006D56E8[][5];
extern s8 D_006D56E9[][5];
extern s8 D_006D56EA[][5];
extern s32 D_006D5690[];
extern f32 D_00239D1C;
void sample_parent_bound_effect_then_hold_fade_and_emit_type1e_parent_particles(Obj250L *e);
void Effect_InitOwnerEffect(Obj250L *p, s32 k, s32 b, DrawObjFull *owner);
void set_three_model_instance_scale_fields(void *o, f32 x, f32 y, f32 z);
void Effect_TurnParts(Obj250L *p);
extern f32 D_00239D20;
extern f32 D_00239D24;

#endif

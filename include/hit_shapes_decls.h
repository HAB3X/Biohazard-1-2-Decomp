/* BOTH GAMES | include > hit_shapes_decls.h */
#ifndef HIT_SHAPES_DECLS_H
#define HIT_SHAPES_DECLS_H

#include "common.h"
#include "options.h"
#include "object.h"
#include "model.h"
#include "game.h"
#include "gamedecl.h"
#include "ver.h"
#include "actor_step.h"
#include "vu0.h"

extern DrawObjFull gPlayers[];
extern u32 gCharacterCount;          /* players */
void *memset(void *p, s32 c, u32 n);
void Vec3_Sub(f32 *out, f32 *to, f32 *from);    /* SUBMAIN.BIN */
s16 Geom_HeadingTo(const f32 *a, const f32 *b);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
u8 test_sphere_overlap(f32 ra, f32 rb, f32 *ca, f32 *cb, f32 *push);
void push_actor_pair_apart(s8 ki, s8 kj, f32 *push);

#endif

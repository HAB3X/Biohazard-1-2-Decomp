#ifndef GIANT_SPIDER_DECLS_H
#define GIANT_SPIDER_DECLS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "script.h"
#include "vu0.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "giant_spider.h"

void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, s32 a, s32 b);
void Char_BounceHeadingOffWall(Thing *t, f32 *v);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
extern Vec3 D_006FD158;
extern Vec3 D_006FD168;
extern void (*jtbl_006FD110[])(Thing *t);
s16 Enemy_RandomWaitFrames();
extern Vec3 D_006FD210;
extern Vec3 D_006FD220;
s16 func_00346C50(f32 *a, f32 *b);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void PointToPoint(f32 *out, f32 *a, f32 *b);
void flQuatMul(f32 *a, f32 *b, f32 *out);

#endif

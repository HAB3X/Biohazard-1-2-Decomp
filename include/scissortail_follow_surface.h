/* BOTH GAMES | include > scissortail_follow_surface.h */
#ifndef SCISSORTAIL_FOLLOW_SURFACE_H
#define SCISSORTAIL_FOLLOW_SURFACE_H

#include "common.h"
#include "thing.h"

extern f32 kAlmostOne;

s32 Scissortail_CheckSideWall(Thing *t, s16 yaw, s8 side);
s32 probe_oriented_lateral_segment_and_admit_turn_on_height_or_missing_contact_candidate(
    Thing *t, s16 yaw, s8 side, f32 *normal);
void Quat_FromDirections(f32 *a, f32 *b, f32 *q);

#endif

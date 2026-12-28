/* FILE 2 ONLY | include > coll_sweep_crosses_plane_f2.h */
#ifndef COLL_SWEEP_CROSSES_PLANE_F2_H
#define COLL_SWEEP_CROSSES_PLANE_F2_H

#include "common.h"
#include "vu0.h"

/* An end of the way. */
typedef struct {
    f32 v[3];
} SweptPoint;



void PointToPoint(f32 *, const f32 *, const f32 *);

s32 Coll_SweepCrossesPlane(SweptPoint *line, f32 *normal, f32 *on, f32 *hit);

#endif

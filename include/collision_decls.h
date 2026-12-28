/* BOTH GAMES | include > collision_decls.h */
#ifndef COLLISION_DECLS_H
#define COLLISION_DECLS_H

#include "common.h"
#include "game_types.h"

extern CollTri gObjectTris[0x1F];
extern CollTri *gHitWalls[]; /* the triangles hit this time */
extern f32 D_006DB1C0[][2]; /* per quarter of a cell: which way the next cells lie */
extern s16 gTouchedWallCount;
extern s8 gPushingWallCount;
/* The walls the sphere touched this frame (up to 6). */
extern s16 gWallTouchIsEdge[]; /* 1: touched at an edge or corner */
extern s16 gWallTouchSide[]; /* the side (1: behind the plane) and 2: past it */
extern f32 gWallTouchOnPlane[][3]; /* the point on the plane (edge touches) */
extern f32 gWallTouchPoint[][3]; /* the point touched */
extern f32 gWallTouchFrom[][3]; /* where the sphere was */
extern CollTri gTouchedWalls[]; /* the walls */
extern s8 gPushingWalls[8]; /* the walls that pushed this time */
extern f32 gPushLimitShare; /* the longest push, as a share of the move */
s32 Coll_TriangleCounts(CollTri *t, u32 want, u32 skip, s32 open);

#endif

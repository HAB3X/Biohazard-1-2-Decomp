/* BOTH GAMES | include > coll_find_ball_hit.h */
#ifndef COLL_FIND_BALL_HIT_H
#define COLL_FIND_BALL_HIT_H

#include "common.h"
#include "coll_grid.h"
#include "vu0.h"
#include "coll_find_ball_hit_decl.h"

/* What coll_find_ball_hit.c uses. */
extern f32 D_006DB1C0[][2]; /* per quarter of a cell: which way the next cells lie */
extern s32 gObjectTriList[];   /* the objects' triangles */
s32 Coll_Grid0CellsOnSegment(const f32 *from, const f32 *to, s32 **out);
s32 Coll_CellQuarter(const f32 *p);
s32 Coll_IsOverGrid0(const f32 *p);
CollTri **Coll_GetGrid0Triangles(const f32 *p);
s32 Coll_NearestTriangleHitWithRadius(CollTri **list, const f32 *from, f32 *to, f32 radius, f32 *hit, f32 *normal,
                                      u32 mask, u32 b, s32 *kind);

#endif

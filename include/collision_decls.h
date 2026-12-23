/* BOTH GAMES | include > collision_decls.h */
#ifndef COLLISION_DECLS_H
#define COLLISION_DECLS_H

#include "common.h"
#include "game_types.h"

extern CollTri gObjectTris[0x1F];
extern CollTri *D_0070F120[]; /* the triangles hit this time */
extern f32 D_006DB1C0[][2]; /* per quarter of a cell: which way the next cells lie */
extern s16 D_0023BECC;
extern s8 D_0023BEC8;
/* The walls the sphere touched this frame (up to 6). */
extern s16 D_0070EE50[]; /* 1: touched at an edge or corner */
extern s16 D_0070EE60[]; /* the side (1: behind the plane) and 2: past it */
extern f32 D_0070EE70[][3]; /* the point on the plane (edge touches) */
extern f32 D_0070EED0[][3]; /* the point touched */
extern f32 D_0070EF30[][3]; /* where the sphere was */
extern CollTri D_0070EF90[]; /* the walls */
extern s8 D_0023BED0[8]; /* the walls that pushed this time */
extern f32 D_00239E70; /* the longest push, as a share of the move */

#endif

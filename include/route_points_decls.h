/* BOTH GAMES | include > route_points_decls.h */
#ifndef ROUTE_POINTS_DECLS_H
#define ROUTE_POINTS_DECLS_H

#include "vu0.h"

/* What route_points.c uses. */
extern s32 *D_00306634[];   /* the points of all rooms */
extern u8 gRoomVariant[];

f32 Angle_Sin16(s16 a);
f32 Angle_Cos16(s16 a);
u16 random_number(s32 n);

#endif

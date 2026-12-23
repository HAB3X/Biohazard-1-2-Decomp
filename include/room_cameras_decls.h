/* BOTH GAMES | include > room_cameras_decls.h */
#ifndef ROOM_CAMERAS_DECLS_H
#define ROOM_CAMERAS_DECLS_H

#include "common.h"

extern u8 D_006D6CD0[4][4]; /* the corners of end 0, by unkF0 & 3 */
extern u8 D_006D6CE0[4][4]; /* end 1, by (unkF0 >> 16) & 3 */
extern f32 D_00239EAC;
void find_nearest_point_on_line_3d(f32 *a, f32 *b, f32 *c, f32 *out);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
f32 flFraction(f32 x);
f32 Math_EaseBetween(f32 from, f32 to, f32 t, f32 ease);

#endif

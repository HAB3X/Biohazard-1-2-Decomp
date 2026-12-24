/* BOTH GAMES | include > angles_between_points.h */
#ifndef ANGLES_BETWEEN_POINTS_H
#define ANGLES_BETWEEN_POINTS_H

#include "common.h"

/* The yaw and the pitch from one point to another, as 16-bit angles. Kept out of ingame_decls.h because
   engine/drawing/effect_draw.c has to be compiled without these two prototypes (see its first comment). */
u16 get_yaw_between_points(const f32 *a, const f32 *b);
u16 get_pitch_between_points(const f32 *a, const f32 *b);

#endif

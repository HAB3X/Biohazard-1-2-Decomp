/* FILE 1 ONLY | include > light_key_interpolate_f1_decls.h */
#ifndef LIGHT_KEY_INTERPOLATE_F1_DECLS_H
#define LIGHT_KEY_INTERPOLATE_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "room_lights.h"



extern RoomLight *D_0023BF58;
void bezier_point_xyz(f32 t, const f32 *a, const f32 *b, const f32 *c, f32 *out);
void *memcpy(void *dst, const void *src, u32 n);
#endif

/* FILE 2 ONLY | include > light_set_from_keys_f2.h */
#ifndef LIGHT_SET_FROM_KEYS_F2_H
#define LIGHT_SET_FROM_KEYS_F2_H

#include "common.h"
#include "room_lights.h"






extern s32 D_3617E8[];
extern u8 D_3137AC[];
extern RoomLight *D_0023BF58;

f32 Coll_GetFloorSubKind();
void bezier_point_xyz(f32, f32 *, f32 *, f32 *, f32 *);
void *memcpy(void *, const void *, u32);

void LightKey_Interpolate(s8 n);

#endif

/* FILE 2 ONLY | include > char_place_at_door_f2.h */
#ifndef CHAR_PLACE_AT_DOOR_F2_H
#define CHAR_PLACE_AT_DOOR_F2_H

#include "common.h"
#include "row_views_f2.h"
#include "effect.h"

extern DoorBits D_0048AFB4[];     /* per room: a bit per door that is broken down */
extern RoomModelMats D_00470090;
extern u8 D_0023A8F0[];           /* per door type: the first of its actions, counted from 1 */
extern Vec3 gDoorWalkOffsets[];
extern Vec3 gDoorStandOffsets[];

void Vec3_Add();

#endif

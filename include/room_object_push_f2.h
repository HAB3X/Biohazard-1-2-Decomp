/* FILE 2 ONLY | include > room_object_push_f2.h */
#ifndef ROOM_OBJECT_PUSH_F2_H
#define ROOM_OBJECT_PUSH_F2_H

#include "common.h"
#include "roomslot.h"
#include "vu0.h"

extern u8 gRoomGrid[];
extern f32 D_00249320;  /* a way as good as none */
extern f32 D_002492C0;  /* what is taken instead of none */

s32 Grid_GetPushOff(RoomExtraSlot *r, Vec3 *out);
s32 Grid_FindBlockedSides(RoomExtraSlot *r, Vec3 *move);
s32 Grid_GetPushToClearSide(RoomExtraSlot *r, Vec3 *from, Vec3 *out);

#endif

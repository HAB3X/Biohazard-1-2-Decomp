/* FILE 2 ONLY | include > room_cam_is_player_in_box_f2.h */
#ifndef ROOM_CAM_IS_PLAYER_IN_BOX_F2_H
#define ROOM_CAM_IS_PLAYER_IN_BOX_F2_H

#include "common.h"
#include "object.h"
#include "vu0.h"
#include "game_setup.h"
#include "room_cameras_externs.h"

s32 UnitNormalVectorCCW(const f32 *a, const f32 *b, const f32 *p, f32 *out);
s32 Plane_IsPointInFrontF2(f32 *p, f32 *q, f32 *n);

s8 RoomCam_IsPlayerInBox(u16 unused, void *cam);

#endif

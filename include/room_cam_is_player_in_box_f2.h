/* FILE 2 ONLY | include > room_cam_is_player_in_box_f2.h */
#ifndef ROOM_CAM_IS_PLAYER_IN_BOX_F2_H
#define ROOM_CAM_IS_PLAYER_IN_BOX_F2_H

#include "common.h"
#include "vu0.h"

/* A camera, as far as the eight corners of its box. */
typedef struct {
    u8 unk0[0x28];
    s32 at[8][3];
} CameraBox;

/* A player, as far as where it is. */
typedef struct {
    u8 unk0[0x38];
    Vec3 pos;           /* 0x38 */
    u8 unk44[0x1100 - 0x44];
} CameraPlayer;

extern CameraPlayer gPlayers[];
extern u8 D_3B31F4[];

s32 UnitNormalVectorCCW();
s32 Plane_IsPointInFrontF2();

s8 RoomCam_IsPlayerInBox(u16 unused, void *cam);

#endif

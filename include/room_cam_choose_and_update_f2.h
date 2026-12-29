/* FILE 2 ONLY | include > room_cam_choose_and_update_f2.h */
#ifndef ROOM_CAM_CHOOSE_AND_UPDATE_F2_H
#define ROOM_CAM_CHOOSE_AND_UPDATE_F2_H

#include "common.h"
#include "room_cameras_externs.h"

s8 RoomCam_IsPlayerInBox(u16 unused, void *cam);
void Camera_SendToRenderer(void);
void RoomLight_SetCurrent(u8);
void *memcpy(void *, const void *, u32);
void RoomCam_SetFixed(RoomCam *c);
void RoomCam_SetPath(RoomCam *c);
void RoomCam_SetRail(RoomCam *c);

void RoomCam_ChooseAndUpdate(void);

#endif

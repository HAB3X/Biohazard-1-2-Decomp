/* FILE 2 ONLY | include > room_camera_update_override_f2.h */
#ifndef ROOM_CAMERA_UPDATE_OVERRIDE_F2_H
#define ROOM_CAMERA_UPDATE_OVERRIDE_F2_H

#include "common.h"
#include "object.h"
#include "room_camera_update_override_f1_decls.h"

void *create_callback_task(void *owner, void *fn);
void Camera_SendToRenderer(void);
void RoomCam_ChooseAndUpdate(void);

#endif

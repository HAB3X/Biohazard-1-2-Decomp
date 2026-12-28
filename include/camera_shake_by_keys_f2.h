/* FILE 2 ONLY | include > camera_shake_by_keys_f2.h */
#ifndef CAMERA_SHAKE_BY_KEYS_F2_H
#define CAMERA_SHAKE_BY_KEYS_F2_H

#include "common.h"
#include "cam_height_step.h"

extern u8 D_3B31F5[];               /* the special view that has the camera, 0 for none (gRoomCameras + 0x25) */
extern u8 D_3B31F7[];               /* 1 while the shake may run (gRoomCameras + 0x27) */
extern CamHeightKey *D_24980C[2];   /* the two lists of keys; a key at frame -1 ends a list */
extern f32 gCameraTarget[3];        /* what the camera looks at */

s32 Task_Free();

void Task_ShakeCameraByKeys(CamHeightTask *t);

#endif

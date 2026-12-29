/* FILE 2 ONLY | include > camera_shake_by_keys_f2.h */
#ifndef CAMERA_SHAKE_BY_KEYS_F2_H
#define CAMERA_SHAKE_BY_KEYS_F2_H

#include "common.h"
#include "cam_height_step.h"
#include "room_cameras_externs.h"

extern CamHeightKey *gCameraShakeCurves[2]; /* the two lists of keys; a key at frame -1 ends a list */
extern f32 gCameraTarget[3];        /* what the camera looks at */

s32 Task_Free();

void Task_ShakeCameraByKeys(CamHeightTask *t);

#endif

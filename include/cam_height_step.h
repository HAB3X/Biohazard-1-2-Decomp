/* BOTH GAMES | include > cam_height_step.h */
#ifndef CAM_HEIGHT_STEP_H
#define CAM_HEIGHT_STEP_H

/* The tasks that bob or shake the room camera by a list of keys: Task_StepCamHeightCurve in File 1
   (game/not_sorted_yet/effects_pools_and_room_camera.c), Task_ShakeCameraByKeys in File 2
   (game/camera/camera_shake_by_keys_f2.c). */

#include "common.h"

/* A key: a height and the frame it is reached at. */
typedef struct {
    f32 val;
    s32 frame;          /* 0x04: -1 ends the list */
} CamHeightKey;

typedef struct {
    u8 pad0[4];
    u8 bank;            /* 0x04: which of the two lists */
    u8 pad5[3];
    u8 step;            /* 0x08: 0 the wait, 1 follows the keys */
    u8 pad9[3];
    s16 frame;          /* 0x0C: the frame in the list */
    s16 keyIdx;         /* 0x0E: the key it has passed */
    s16 age;            /* 0x10: the frames left to wait, then the frames it has run */
    s16 maxAge;         /* 0x12: how many frames it runs; -1: no end */
    u8 pad14[0x70 - 0x14];
    f32 scale;          /* 0x70: how strong */
} CamHeightTask;

extern CamHeightKey *gCameraShakeCurves[2];
extern f32 gCameraPos[];

void Task_StepCamHeightCurve(void *taskIn);

#endif

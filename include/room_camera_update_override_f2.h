/* FILE 2 ONLY | include > room_camera_update_override_f2.h */
#ifndef ROOM_CAMERA_UPDATE_OVERRIDE_F2_H
#define ROOM_CAMERA_UPDATE_OVERRIDE_F2_H

#include "common.h"

/* A camera, as far as whether it is on. */
typedef struct {
    u8 on;              /* 0x00 */
    u8 kind;            /* 0x01 */
    u8 unk2;
    u8 light;           /* 0x03 */
    u8 unk4[0x194];
} OverrideCam;

/* The cameras, as far as what overrides them. */
typedef struct {
    s8 ready;           /* 0x00 */
    s8 count;           /* 0x01 */
    s8 step;            /* 0x02 */
    u8 now;             /* 0x03 */
    u8 changed;         /* 0x04 */
    u8 forced;          /* 0x05 */
    u16 forcedTime;     /* 0x06 */
    u8 unk8[0x1D];
    u8 mode;            /* 0x25 */
    u8 wait;            /* 0x26 */
    u8 unk27[9];
    OverrideCam cams[1];        /* 0x198 */
} OverrideCamWork;

/* A player, as far as its motion. */
typedef struct {
    u8 unk0[0x54B];
    u8 motionKind;      /* 0x54B */
    u8 unk54C[0xBB8 - 0x54C];
    s32 flags;          /* 0xBB8 */
    u8 unkBBC[0x1100 - 0xBBC];
} CameraSubject;

/* The task that moves the camera. */
typedef struct {
    u8 unk0[4];
    u8 kind;
} ViewTask;

extern OverrideCamWork gRoomCameras;
extern CameraSubject gPlayers[];
extern u8 D_3B31F4[];
extern u8 D_3B31F5[];
extern u16 D_3B31D6[];
extern u8 D_491359[];

void *create_callback_task();
void RoomCamera_RunItemOrDoorView();
void Task_LightFollowPlayer();
void Camera_SendToRenderer(void);
void RoomCam_ChooseAndUpdate(void);

void RoomCamera_UpdateOverride(void);

#endif

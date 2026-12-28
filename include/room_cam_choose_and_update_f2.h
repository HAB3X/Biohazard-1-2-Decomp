/* FILE 2 ONLY | include > room_cam_choose_and_update_f2.h */
#ifndef ROOM_CAM_CHOOSE_AND_UPDATE_F2_H
#define ROOM_CAM_CHOOSE_AND_UPDATE_F2_H

#include "common.h"

/* A camera of the room. */
typedef struct {
    u8 on;              /* 0x00 */
    u8 kind;            /* 0x01 */
    u8 unk2;
    u8 light;           /* 0x03 */
    u8 unk4[0x154 - 4];
    u32 shown[4];       /* 0x154 */
    u8 unk164[3];
    u8 order;           /* 0x167 */
    u8 unk168[0x20];
    u8 fog[8];          /* 0x188 */
    u32 flags;          /* 0x190 */
    u32 zoom;           /* 0x194 */
} RoomCamRow;

/* The cameras of the room, and which one is used. */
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
    RoomCamRow cams[1];        /* 0x198 */
} RoomCamWork;

/* The room, as far as which of its parts show. */
typedef struct {
    u8 unk0[0x872];
    u16 n;              /* 0x872 */
    u8 unk874[0x2C];
    u8 marks[1];        /* 0x8A0 */
} ShownParts;

/* The world's state, as far as what the camera has shown. */
typedef struct {
    u8 unk0[0x290];
    u8 seen[4];
} SeenFlags;

extern RoomCamWork gRoomCameras;
extern ShownParts D_00470090;
extern SeenFlags gWorldState;
extern u8 D_3B31D4[];
extern s8 D_3B31D0[];
extern u16 D_3B31D6[];
extern u8 D_3B31D5[];
extern u16 D_3B31FC[];
extern RoomCamRow *D_3B31E8[];
extern u8 D_003AEF6C[];

s8 RoomCam_IsPlayerInBox(u16 unused, void *cam);
void Camera_SendToRenderer(void);
void RoomLight_SetCurrent(u8);
void *memcpy(void *, const void *, u32);
void RoomCam_SetFixed();
void RoomCam_SetPath();
void RoomCam_SetRail();

void RoomCam_ChooseAndUpdate(void);

#endif

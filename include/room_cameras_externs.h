/* BOTH GAMES | include > room_cameras_externs.h */
#ifndef ROOM_CAMERAS_EXTERNS_H
#define ROOM_CAMERAS_EXTERNS_H

#include "common.h"

extern u8 D_006D6CD0[4][4]; /* the corners of end 0, by endCorners & 3 */
extern u8 D_006D6CE0[4][4]; /* end 1, by (endCorners >> 16) & 3 */
extern f32 D_00239EAC;
void find_nearest_point_on_line_3d(f32 *a, f32 *b, f32 *c, f32 *out);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
f32 flFraction(f32 x);
f32 Math_EaseBetween(f32 from, f32 to, f32 t, f32 ease);
f32 Camera_FovFromZoom(f32 lens);
extern u8 D_0048AC10[]; /* (0x290-0x293: the camera's four switches) */
typedef struct RoomCam {
u8 on;
u8 type;
u8 unk2;
u8 light;           /* the room light it switches on (RoomLight_SetCurrent) */
s32 angles[4];      /* [0] [1]: a fixed camera's angles; [2] [3]: the roll at end 0 and at end 1 */
f32 fov0;           /* the field of view at end 0 (a fixed camera's) */
f32 fov1;           /* and at end 1 */
f32 eye[3];         /* where the eye was put last */
s32 zone[8][3];     /* the eight corners of the box it covers (RoomCam_IsPlayerInside) */
s32 pts[4][2][3];
f32 len0;
f32 len3;
s32 endCorners;     /* which corners make each end: bits 0-1 end 0, bits 16-17 end 1 (D_006D6CD0, D_006D6CE0) */
f32 ends[2][2][3];
f32 dirs[4][3];
u8 parts[0x10];     /* one bit per room part: the parts shown from it */
u8 unk164;
u8 prev;
u8 next;
u8 priority;        /* a camera of lower priority waits 8 frames before it takes over */
f32 unk168[3];
f32 unk174[3];
f32 pathPos;
struct RoomCam *head;
u8 unk188[8];
s32 switches;       /* bits 0-3: the four camera switches it sets (D_0048AC10 + 0x290) */
s32 unk194;
} RoomCam;
typedef struct {
s8 unk0;
s8 count;
u8 unk2;
u8 unk3;
u8 unk4;
u8 cur;
u16 unk6;
f32 ratio0Eased;    /* ratio0, eased toward it each frame on the same camera */
f32 ratio1Eased;
f32 ratio0;         /* how far our player is between end 0's edges (RoomCam_PlayerRatio) */
f32 ratio1;         /* and end 1's */
struct RoomCam *lastCam; /* the camera the eased ratios belong to */
u8 unk1C[8];
u8 playerNo;        /* our player (gGame.playerNo) */
u8 unk25;
u8 sameFrames;      /* frames on the same camera, up to 0xFF */
u8 unk27;
f32 unk28;
#ifdef VERSION_F2
u8 unk2C[4];
#else
u8 unk2C[8];
#endif
RoomCam cams[32];
} RoomCams;
typedef struct {
u16 unk0;
u16 time;
Vec3 pos;
u8 unk10[4];
f32 fov;
s32 roll;
f32 tan[3];
u8 unk28[8];
f32 rollEase;
f32 fovEase;
} CamKey;
extern RoomCams gRoomCameras;
extern CamKey *D_0023BD48; /* the eye's key now */
extern CamKey *D_0023BD4C; /* the target's */

#endif

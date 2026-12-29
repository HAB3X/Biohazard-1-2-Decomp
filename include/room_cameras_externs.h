/* BOTH GAMES | include > room_cameras_externs.h */
#ifndef ROOM_CAMERAS_EXTERNS_H
#define ROOM_CAMERAS_EXTERNS_H

#include "common.h"
#include "world_state.h"

extern u8 gCamEnd0Corners[4][4]; /* the corners of end 0, by endCorners & 3 */
extern u8 gCamEnd1Corners[4][4]; /* end 1, by (endCorners >> 16) & 3 */
extern f32 D_00239EAC;
void find_nearest_point_on_line_3d(f32 *a, f32 *b, f32 *c, f32 *out);
void PointToPoint(f32 *out, const f32 *a, const f32 *b);
f32 flFraction(f32 x);
f32 Math_EaseBetween(f32 from, f32 to, f32 t, f32 ease);
f32 Camera_FovFromZoom(f32 lens);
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
s32 endCorners;     /* the corners of each end: bits 0-1 end 0 (gCamEnd0Corners), bits 16-17 end 1 (gCamEnd1Corners) */
f32 ends[2][2][3];
f32 dirs[4][3];
s32 parts[4];       /* one bit per room part: the parts shown from it */
u8 pathStart;       /* 0x164: (type 8) its place in the chain (pathPos) */
u8 prev;
u8 next;
u8 priority;        /* a camera of lower priority waits 8 frames before it takes over */
f32 eyeBend[3];     /* 0x168: (type 8) the point the eye's curve bends toward */
f32 targetBend[3];  /* 0x174: and the look-at point's */
f32 pathPos;
struct RoomCam *head;
u8 shownEffects[8]; /* 0x188: one bit for each effect that shows from it (Effect_ShowFromMask) */
s32 switches;       /* bits 0-3: the four camera switches it sets (WorldState.cameraSwitch) */
u32 unk194;
} RoomCam;
/* What runs the camera instead of the room's own cameras (RoomCams.view). */
enum CameraView {
    CAMERA_VIEW_FOLLOW_AT_DOOR = 1, /* follow our player while they are busy at a door */
    CAMERA_VIEW_THROUGH_DOOR = 2,   /* look through the door they open */
    CAMERA_VIEW_LET_GO = 3,         /* let go of a forced camera at once */
    CAMERA_VIEW_FORCED = 4,         /* hold one room camera for a time */
    CAMERA_VIEW_HEIGHT_CURVE = 5    /* (File 1) move the camera's height along a curve */
};

/* The room's cameras. */
typedef struct {
s8 ready;                            /* 0x00: the room's cameras are set up */
s8 count;                            /* 0x01 */
s8 step;                             /* 0x02: the step of the special view */
u8 now;                              /* 0x03: the camera on screen (0xFF: none) */
u8 changed;                          /* 0x04: 1 in the frame another camera took over */
u8 forced;                           /* 0x05: the camera a script or job forced (0xFF: none) */
u16 forcedTime;                      /* 0x06: frames left of it; 0xFFFF and 0xFFFE do not run out */
f32 ratio0Eased;    /* ratio0, eased toward it each frame on the same camera */
f32 ratio1Eased;
f32 ratio0;         /* how far our player is between end 0's edges (RoomCam_PlayerRatio) */
f32 ratio1;         /* and end 1's */
struct RoomCam *lastCam; /* the camera the eased ratios belong to */
u8 shownEffects[8]; /* 0x1C: the camera's, copied on a change; Effect_ShowFromMask reads the first word */
u8 playerNo;        /* our player (gGame.playerNo) */
u8 view;                             /* 0x25: the special view asked for (RoomCamera_UpdateOverride), 0 none */
u8 sameFrames;      /* frames on the same camera, up to 0xFF */
#ifdef VERSION_F2
u8 shaking;         /* 0x27: 1 while the shake may run (Task_ShakeCameraByKeys) */
#else
u8 curve;           /* 0x27: (view 5) which curve of heights */
#endif
f32 unk28;
#ifdef VERSION_F2
u16 camValueHigh;   /* 0x2C: the top half of the camera's unk194 */
u8 unk2E[2];
#else
union {
u8 unk2C[8];
struct {
s16 curveWait;      /* 0x2C: (view 5) frames before it starts */
s16 curveTime;      /* 0x2E: how long it runs, -1 for no end */
f32 curveScale;     /* 0x30: times the curve's heights */
};
};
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
extern CamKey *gMsgEyeKey; /* the eye's key now */
extern CamKey *gMsgTargetKey; /* the target's */

#endif

/* BOTH GAMES | include > room_camera_update_override_f1_decls.h */
#ifndef ROOM_CAMERA_UPDATE_OVERRIDE_F1_DECLS_H
#define ROOM_CAMERA_UPDATE_OVERRIDE_F1_DECLS_H

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "room_cameras_externs.h"

/* What runs the camera instead of the room's own cameras (RoomCams.view). */
enum CameraView {
    CAMERA_VIEW_FOLLOW_AT_DOOR = 1, /* follow our player while they are busy at a door */
    CAMERA_VIEW_THROUGH_DOOR = 2,   /* look through the door they open */
    CAMERA_VIEW_LET_GO = 3,         /* let go of a forced camera at once */
    CAMERA_VIEW_FORCED = 4,         /* hold one room camera for a time */
    CAMERA_VIEW_HEIGHT_CURVE = 5    /* (File 1) move the camera's height along a curve */
};

#define CAMERA_NONE 0xFF
#define FORCED_UNTIL_LET_GO 0xFFFF  /* no time limit; still ends when the player becomes busy */
#define FORCED_ALWAYS 0xFFFE        /* no time limit, and a busy player does not end it */
/* DrawObjFull.status: the player is busy, which ends a forced camera. */
#define CAMERA_PLAYER_BUSY VER(0x20000, 0x4000000)

/* What the others see the player doing (DrawObjFull.motionKind) while a door view lasts. */
#define MOTION_KIND_AT_DOOR 0xA
#define MOTION_KIND_AT_DOOR_LOOK 0x3A   /* the same, for the actions 0x28 and 0x29 */

/* The task of a door view, as far as which view it is (RoomCamera_RunItemOrDoorView). */
typedef struct {
    u8 unk0[4];
    u8 kind;            /* 0x04: 1 behind our player, 2 at the door it went through */
} DoorViewTask;

extern DrawObjFull gPlayers[];
void RoomCamera_RunItemOrDoorView();
void Task_PlaceDoorLight(void);
void Task_StepCamHeightCurve();
void Task_LightFollowPlayer();
#endif

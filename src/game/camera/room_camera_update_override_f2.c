// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > camera > room_camera_update_override_f2.c */
/* When something else has the room camera, in File 2: a door view or a forced camera. File 1's copy is
   room_camera_update_override_f1.c. */

#include "common.h"
#include "game.h"
#include "room_camera_update_override_f2.h"

/* Every frame of play (Game_UpdateFrame): runs the special view something asked for (gRoomCameras.view), or picks the
   room's normal camera when there is none or it has just ended. The special views:
   1 follow our player while they are busy at a door (motion kind 0xA) or in motion kind 0x3A;
   2 look through the door they open (motion kind 0xA). Both start RoomCamera_RunDoorView and a door light, and
   end when the motion ends; until then the normal camera is not picked, but for
   once in the first frame of view 2;
   3 end a forced camera at once;
   4 count a forced camera's time down (frames, 30 a second; the times 0xFFFF and 0xFFFE never run out; any time but
     0xFFFE also ends when the player becomes busy, status bit 0x4000000); the map cannot be opened meanwhile.
   match: the views that end jump to the one call at the end; with the call written out at each place the function is
   ten instructions longer. */
void RoomCamera_UpdateOverride(void) {
    RoomCams *cams = &gRoomCameras;
    DrawObjFull *p = &gPlayers[gRoomCameras.playerNo];
    DoorViewTask *t;

    switch (gRoomCameras.view) {
    case CAMERA_VIEW_FOLLOW_AT_DOOR:
        switch (cams->step) {
        case 0:
            if (p->motionKind != MOTION_KIND_AT_DOOR && p->motionKind != MOTION_KIND_AT_DOOR_LOOK) {
                goto choose;
            }
            cams->step++;
            /* fall through */
        case 1:
            if (p->motionKind == MOTION_KIND_AT_DOOR || p->motionKind == MOTION_KIND_AT_DOOR_LOOK) {
                t = create_callback_task(0, RoomCamera_RunDoorView);
                if (t != NULL) {
                    t->kind = 1;
                    create_callback_task(0, Task_LightFacePlayerOnce);
                    cams->now = CAMERA_NONE;
                    cams->step++;
                } else {
                    cams->view = 0;
                }
            } else {
                cams->view = 0;
                goto choose;
            }
            break;
        case 2:
            if (p->motionKind != MOTION_KIND_AT_DOOR && p->motionKind != MOTION_KIND_AT_DOOR_LOOK) {
                cams->view = 0;
                goto choose;
            }
            break;
        }
        Camera_SendToRenderer();
        return;
    case CAMERA_VIEW_THROUGH_DOOR:
        switch (cams->step) {
        case 0:
            cams->step++;
            RoomCam_ChooseAndUpdate();
            /* fall through */
        case 1:
            if (p->motionKind == MOTION_KIND_AT_DOOR) {
                t = create_callback_task(0, RoomCamera_RunDoorView);
                if (t != NULL) {
                    t->kind = 2;
                    create_callback_task(0, Task_LightFacePlayerOnce);
                    cams->now = CAMERA_NONE;
                    cams->step++;
                } else {
                    cams->view = 0;
                }
            }
            break;
        case 2:
            if (p->motionKind != MOTION_KIND_AT_DOOR) {
                cams->view = 0;
                goto choose;
            }
            break;
        }
        Camera_SendToRenderer();
        return;
    case CAMERA_VIEW_LET_GO:
        if (cams->forcedTime != 0) {
            if (cams->forced != CAMERA_NONE) {
                cams->cams[cams->forced].on = 0;
            }
            cams->forced = CAMERA_NONE;
            cams->forcedTime = 0;
            cams->view = 0;
            break;
        }
        Camera_SendToRenderer();
        cams->view = 0;
        return;
    case CAMERA_VIEW_FORCED:
        if (cams->forcedTime != 0) {
            gGame.unkB9 = 1; /* the map can't be opened */
            if (cams->forcedTime != FORCED_UNTIL_LET_GO && cams->forcedTime != FORCED_ALWAYS) {
                gRoomCameras.forcedTime--;
            }
            if (cams->forcedTime != FORCED_ALWAYS && (p->status & CAMERA_PLAYER_BUSY)) {
                cams->forcedTime = 0;
            }
            if (cams->forcedTime == 0) {
                if (cams->forced != CAMERA_NONE) {
                    cams->cams[cams->forced].on = 0;
                }
                cams->forced = CAMERA_NONE;
                cams->view = 0;
            }
        } else {
            gRoomCameras.view = 0;
            cams->now = CAMERA_NONE;
        }
        break;
    }
choose:
    RoomCam_ChooseAndUpdate();
}

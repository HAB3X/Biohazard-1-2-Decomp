// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > camera > room_camera_update_override_f2.c */
/* When something else moves File 2's camera. */

#include "common.h"
#include "room_camera_update_override_f2.h"

/* Runs the camera while something else has it: a look at an item or door, a forced camera for a time. Otherwise the
   room's own camera is chosen.
   File 2 only. */
void RoomCamera_UpdateOverride(void) {
    OverrideCamWork *g = &gRoomCameras;
    CameraSubject *o = &gPlayers[D_3B31F4[0]];
    ViewTask *t;

    switch (D_3B31F5[0]) {
    case 1:
        switch (g->step) {
        case 0:
            if (o->motionKind != 0xA && o->motionKind != 0x3A) {
                goto choose;
            }
            g->step++;
        case 1:
            if (o->motionKind == 0xA || o->motionKind == 0x3A) {
                t = create_callback_task(0, RoomCamera_RunItemOrDoorView);
                if (t != NULL) {
                    t->kind = 1;
                    create_callback_task(0, Task_LightFollowPlayer);
                    g->now = 0xFF;
                    g->step++;
                } else {
                    g->mode = 0;
                }
            } else {
                g->mode = 0;
                goto choose;
            }
            break;
        case 2:
            if (o->motionKind != 0xA && o->motionKind != 0x3A) {
                g->mode = 0;
                goto choose;
            }
            break;
        }
        Camera_SendToRenderer();
        return;
    case 2:
        switch (g->step) {
        case 0:
            g->step++;
            RoomCam_ChooseAndUpdate();
        case 1:
            if (o->motionKind == 0xA) {
                t = create_callback_task(0, RoomCamera_RunItemOrDoorView);
                if (t != NULL) {
                    t->kind = 2;
                    create_callback_task(0, Task_LightFollowPlayer);
                    g->now = 0xFF;
                    g->step++;
                } else {
                    g->mode = 0;
                }
            }
            break;
        case 2:
            if (o->motionKind != 0xA) {
                g->mode = 0;
                goto choose;
            }
            break;
        }
        Camera_SendToRenderer();
        return;
    case 3:
        if (g->forcedTime != 0) {
            if (g->forced != 0xFF) {
                g->cams[g->forced].on = 0;
            }
            g->forced = 0xFF;
            g->forcedTime = 0;
            g->mode = 0;
            break;
        }
        Camera_SendToRenderer();
        g->mode = 0;
        return;
    case 4:
        if (g->forcedTime != 0) {
            D_491359[0] = 1;
            if (g->forcedTime != 0xFFFF && g->forcedTime != 0xFFFE) {
                D_3B31D6[0]--;
            }
            if (g->forcedTime != 0xFFFE && (o->flags & 0x4000000)) {
                g->forcedTime = 0;
            }
            if (g->forcedTime == 0) {
                if (g->forced != 0xFF) {
                    g->cams[g->forced].on = 0;
                }
                g->forced = 0xFF;
                g->mode = 0;
            }
        } else {
            D_3B31F5[0] = 0;
            g->now = 0xFF;
        }
        break;
    }
choose:
    RoomCam_ChooseAndUpdate();
}

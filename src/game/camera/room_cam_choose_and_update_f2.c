// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > camera > room_cam_choose_and_update_f2.c */
/* Which of the room's cameras shows the player, in File 2. File 1's copy is in room_cameras.c, which says how the
   cameras work. */

#include "common.h"
#include "room.h"
#include "room_cam_choose_and_update_f2.h"

/* Every frame of play: chooses the room camera and points the game's camera with it. A camera a script or a room job
   forces wins. Otherwise it is the switched-on camera of the highest priority whose box holds the player; among equals
   the present one is kept. With none found the present one stays (or camera 0 at the very start), and a change to a
   lower priority waits 8 frames, so the view does not flicker at a box's edge. On a change the new camera's room light
   is set, and the room parts and effects it shows are switched on and the others off. */
void RoomCam_ChooseAndUpdate(void) {
    u16 i;
    u16 j;
    RoomCams *g = &gRoomCameras;
    u8 pick;
    u8 best;
    Room *q;

    gRoomCameras.changed = 0;
    if (gRoomCameras.ready == 0) {
        return;
    }
    pick = 0xFF;
    if (gRoomCameras.forcedTime != 0) {
        pick = gRoomCameras.forced;
    } else {
        for (i = 0, best = pick; i < g->count; i++) {
            if (g->cams[i].on != 0 && (s8)RoomCam_IsPlayerInBox(i, &g->cams[i]) == 1) {
                if (best == 0xFF) {
                    best = g->cams[i].priority;
                    pick = i;
                } else if (best == g->cams[i].priority) {
                    if (g->now == i) {
                        pick = i;
                    }
                } else if (best < g->cams[i].priority) {
                    best = g->cams[i].priority;
                    pick = i;
                }
            }
        }
    }
    if (pick == 0xFF) {
        if (g->now == 0xFF) {
            pick = 0;
        } else {
            Camera_SendToRenderer();
            return;
        }
    }
    if (g->now == pick) {
        if (g->sameFrames < 0xFF) {
            g->sameFrames++;
        }
    } else {
        if (g->now != 0xFF) {
            if (g->cams[g->now].priority > g->cams[pick].priority) {
                if (g->sameFrames < 8) {
                    g->sameFrames++;
                    Camera_SendToRenderer();
                    return;
                }
            }
            g->changed = 1;
        }
        g->now = pick;
        g->sameFrames = 0;
        RoomLight_SetCurrent(g->cams[pick].light);
        q = &D_00470090;
        for (j = 0; j < q->nParts; j++) {
            q->partFlags[j] &= 0xFE;
            if (g->cams[pick].parts[(u32)j >> 5] & (1 << (j % 32))) {
                q->partFlags[j] |= 1;
            }
        }
        memcpy(gRoomCameras.shownEffects, g->cams[pick].shownEffects, 8);
    }
    for (i = 0; i < 4; i++) {
        if (g->cams[pick].switches & (1 << i)) {
            gWorldState.cameraSwitch[i] = 1;
        } else {
            gWorldState.cameraSwitch[i] = 0;
        }
    }
    gRoomCameras.camValueHigh = g->cams[pick].unk194 >> 16;
    switch (g->cams[pick].type) {
    case 1:
        gRoomCameras.lastCam = &g->cams[pick];
        RoomCam_SetFixed(&g->cams[pick]);
        break;
    case 8:
        RoomCam_SetPath(&g->cams[pick]);
        break;
    default:
        RoomCam_SetRail(&g->cams[pick]);
        break;
    }
    Camera_SendToRenderer();
}

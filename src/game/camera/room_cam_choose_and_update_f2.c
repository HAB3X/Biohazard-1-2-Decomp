// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > camera > room_cam_choose_and_update_f2.c */
/* Which camera File 2 uses. */

#include "common.h"
#include "room_cam_choose_and_update_f2.h"

/* Picks the camera whose box holds the player, or the one that is forced; sets its light, fog and what it shows, and
   moves it.
   File 2 only. */
void RoomCam_ChooseAndUpdate(void) {
    u16 i;
    u16 j;
    RoomCamWork *g = &gRoomCameras;
    u8 pick;
    u8 best;
    ShownParts *q;

    D_3B31D4[0] = 0;
    if (D_3B31D0[0] == 0) {
        return;
    }
    pick = 0xFF;
    if (D_3B31D6[0] != 0) {
        pick = D_3B31D5[0];
    } else {
        for (i = 0, best = pick; i < g->count; i++) {
            if (g->cams[i].on != 0 && (s8)RoomCam_IsPlayerInBox(i, &g->cams[i]) == 1) {
                if (best == 0xFF) {
                    best = g->cams[i].order;
                    pick = i;
                } else if (best == g->cams[i].order) {
                    if (g->now == i) {
                        pick = i;
                    }
                } else if (best < g->cams[i].order) {
                    best = g->cams[i].order;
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
        if (g->wait < 0xFF) {
            g->wait++;
        }
    } else {
        if (g->now != 0xFF) {
            if (g->cams[g->now].order > g->cams[pick].order) {
                if (g->wait < 8) {
                    g->wait++;
                    Camera_SendToRenderer();
                    return;
                }
            }
            g->changed = 1;
        }
        g->now = pick;
        g->wait = 0;
        RoomLight_SetCurrent(g->cams[pick].light);
        q = &D_00470090;
        for (j = 0; j < q->n; j++) {
            q->marks[j] &= 0xFE;
            if (g->cams[pick].shown[(u32)j >> 5] & (1 << (j % 32))) {
                q->marks[j] |= 1;
            }
        }
        memcpy(D_003AEF6C, g->cams[pick].fog, 8);
    }
    for (i = 0; i < 4; i++) {
        if (g->cams[pick].flags & (1 << i)) {
            gWorldState.seen[i] = 1;
        } else {
            gWorldState.seen[i] = 0;
        }
    }
    D_3B31FC[0] = g->cams[pick].zoom >> 16;
    switch (g->cams[pick].kind) {
    case 1:
        D_3B31E8[0] = &g->cams[pick];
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

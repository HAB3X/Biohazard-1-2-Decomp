// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > camera > room_cam_is_player_in_box_f2.c */
/* Whether a camera of File 2 sees the player. */

#include "common.h"
#include "room_cam_is_player_in_box_f2.h"

/* Whether the player stands inside the box of a camera: behind all six of its sides.
   File 2 only. */
s8 RoomCam_IsPlayerInBox(u16 unused, void *cam) {
    CameraBox *b = cam;
    Vec3 p;
    Vec3 normal[6];
    Vec3 on[6];
    Vec3 c[3];
    CameraPlayer *o = &gPlayers[D_3B31F4[0]];

    c[0].x = b->at[0][0];
    c[0].y = b->at[0][1];
    c[0].z = b->at[0][2];
    c[1].x = b->at[3][0];
    c[1].y = b->at[3][1];
    c[1].z = b->at[3][2];
    c[2].x = b->at[1][0];
    c[2].y = b->at[1][1];
    c[2].z = b->at[1][2];
    if (UnitNormalVectorCCW(&c[0], &c[1], &c[2], &normal[0]) == 0) {
        return 0;
    }
    on[0] = c[0];
    p = o->pos;
    p.y += 10.0f;
    if (Plane_IsPointInFrontF2(&p, &on[0], &normal[0]) != 0) {
        return 0;
    }
    c[0].x = b->at[0][0];
    c[0].y = b->at[0][1];
    c[0].z = b->at[0][2];
    c[1].x = b->at[1][0];
    c[1].y = b->at[1][1];
    c[1].z = b->at[1][2];
    c[2].x = b->at[4][0];
    c[2].y = b->at[4][1];
    c[2].z = b->at[4][2];
    if (UnitNormalVectorCCW(&c[0], &c[1], &c[2], &normal[1]) == 0) {
        return 0;
    }
    on[1] = c[0];
    p = o->pos;
    p.y += 10.0f;
    if (Plane_IsPointInFrontF2(&p, &on[1], &normal[1]) != 0) {
        return 0;
    }
    c[0].x = b->at[0][0];
    c[0].y = b->at[0][1];
    c[0].z = b->at[0][2];
    c[1].x = b->at[4][0];
    c[1].y = b->at[4][1];
    c[1].z = b->at[4][2];
    c[2].x = b->at[3][0];
    c[2].y = b->at[3][1];
    c[2].z = b->at[3][2];
    if (UnitNormalVectorCCW(&c[0], &c[1], &c[2], &normal[2]) == 0) {
        return 0;
    }
    on[2] = c[0];
    p = o->pos;
    p.y += 10.0f;
    if (Plane_IsPointInFrontF2(&p, &on[2], &normal[2]) != 0) {
        return 0;
    }
    c[0].x = b->at[6][0];
    c[0].y = b->at[6][1];
    c[0].z = b->at[6][2];
    c[1].x = b->at[7][0];
    c[1].y = b->at[7][1];
    c[1].z = b->at[7][2];
    c[2].x = b->at[5][0];
    c[2].y = b->at[5][1];
    c[2].z = b->at[5][2];
    if (UnitNormalVectorCCW(&c[0], &c[1], &c[2], &normal[3]) == 0) {
        return 0;
    }
    on[3] = c[0];
    p = o->pos;
    p.y += 10.0f;
    if (Plane_IsPointInFrontF2(&p, &on[3], &normal[3]) != 0) {
        return 0;
    }
    c[0].x = b->at[6][0];
    c[0].y = b->at[6][1];
    c[0].z = b->at[6][2];
    c[1].x = b->at[2][0];
    c[1].y = b->at[2][1];
    c[1].z = b->at[2][2];
    c[2].x = b->at[7][0];
    c[2].y = b->at[7][1];
    c[2].z = b->at[7][2];
    if (UnitNormalVectorCCW(&c[0], &c[1], &c[2], &normal[4]) == 0) {
        return 0;
    }
    on[4] = c[0];
    p = o->pos;
    p.y += 10.0f;
    if (Plane_IsPointInFrontF2(&p, &on[4], &normal[4]) != 0) {
        return 0;
    }
    c[0].x = b->at[6][0];
    c[0].y = b->at[6][1];
    c[0].z = b->at[6][2];
    c[1].x = b->at[5][0];
    c[1].y = b->at[5][1];
    c[1].z = b->at[5][2];
    c[2].x = b->at[2][0];
    c[2].y = b->at[2][1];
    c[2].z = b->at[2][2];
    if (UnitNormalVectorCCW(&c[0], &c[1], &c[2], &normal[5]) == 0) {
        return 0;
    }
    on[5] = c[0];
    p = o->pos;
    p.y += 10.0f;
    return !Plane_IsPointInFrontF2(&p, &on[5], &normal[5]);
}

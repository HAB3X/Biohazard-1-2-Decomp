// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > camera > room_cam_is_player_in_box_f2.c */
/* Whether File 2's player stands in the part of the room that a camera covers. */

#include "common.h"
#include "room_cam_is_player_in_box_f2.h"

/* The point tested is this far above the player's feet, in game units. */
#define TEST_HEIGHT 10.0f

/* One side of the camera's box, by three of its corners: works out which way the side faces and keeps a point on it,
   then takes the player's place, ready for the test. Leaves the function when the side has no direction.
   File 2 only. */
#define TAKE_SIDE(side, a, b, c)                                                                         \
    corner[0].x = cam->zone[a][0];                                                                       \
    corner[0].y = cam->zone[a][1];                                                                       \
    corner[0].z = cam->zone[a][2];                                                                       \
    corner[1].x = cam->zone[b][0];                                                                       \
    corner[1].y = cam->zone[b][1];                                                                       \
    corner[1].z = cam->zone[b][2];                                                                       \
    corner[2].x = cam->zone[c][0];                                                                       \
    corner[2].y = cam->zone[c][1];                                                                       \
    corner[2].z = cam->zone[c][2];                                                                       \
    if (UnitNormalVectorCCW((f32 *)&corner[0], (f32 *)&corner[1], (f32 *)&corner[2],                     \
                            (f32 *)&normal[side]) == 0) {                                                \
        return 0;                                                                                        \
    }                                                                                                    \
    onSide[side] = corner[0];                                                                            \
    place = *(Vec3 *)player->pos;                                                                        \
    place.y += TEST_HEIGHT

/* Tells whether the player stands inside the box that a room camera covers: behind all six of its sides. The camera is
   chosen this way. The camera's number, the first argument, is not used.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 RoomCam_IsPlayerInBox(u16 unused, void *camera) {
    RoomCam *cam = camera;
    /* match: the calls take each place as (f32 *)&place; with &place.x 42 instructions use other registers. */
    Vec3 place;
    Vec3 normal[6];
    Vec3 onSide[6];
    Vec3 corner[3];
    DrawObjFull *player = &gPlayers[gRoomCameras.playerNo];

    /* match: the six sides are written out; the original has no loop and no table of corners. */
    TAKE_SIDE(0, 0, 3, 1);
    if (Plane_IsPointInFrontF2((f32 *)&place, (f32 *)&onSide[0], (f32 *)&normal[0]) != 0) {
        return 0;
    }
    TAKE_SIDE(1, 0, 1, 4);
    if (Plane_IsPointInFrontF2((f32 *)&place, (f32 *)&onSide[1], (f32 *)&normal[1]) != 0) {
        return 0;
    }
    TAKE_SIDE(2, 0, 4, 3);
    if (Plane_IsPointInFrontF2((f32 *)&place, (f32 *)&onSide[2], (f32 *)&normal[2]) != 0) {
        return 0;
    }
    TAKE_SIDE(3, 6, 7, 5);
    if (Plane_IsPointInFrontF2((f32 *)&place, (f32 *)&onSide[3], (f32 *)&normal[3]) != 0) {
        return 0;
    }
    TAKE_SIDE(4, 6, 2, 7);
    if (Plane_IsPointInFrontF2((f32 *)&place, (f32 *)&onSide[4], (f32 *)&normal[4]) != 0) {
        return 0;
    }
    TAKE_SIDE(5, 6, 5, 2);
    return !Plane_IsPointInFrontF2((f32 *)&place, (f32 *)&onSide[5], (f32 *)&normal[5]);
}

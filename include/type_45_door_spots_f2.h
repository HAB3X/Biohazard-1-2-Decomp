/* FILE 2 ONLY | include > type_45_door_spots_f2.h */
#ifndef TYPE_45_DOOR_SPOTS_F2_H
#define TYPE_45_DOOR_SPOTS_F2_H

#include "common.h"

/* Where enemy type 45 goes in a room (type_45_door_data_f2.c). */
typedef struct {
    u8 kind;    /* 0: a door; 1: a fixed pose */
    u8 which;   /* the door's number, or the pose's */
} DoorSpot;

/* A fixed pose. */
typedef struct {
    Vec3 pos;
    s16 yaw;
} DoorSpotPose;

extern DoorSpot D_0071CD80[];
extern DoorSpotPose D_0071CDD0[];

#endif

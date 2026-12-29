/* BOTH GAMES | include > thanatos_record.h */
#ifndef THANATOS_RECORD_H
#define THANATOS_RECORD_H

#include "common.h"
#include "ver.h"

/* Thanatos's own part of its record, from where the shared Enemy leaves each type its own use. */
typedef struct {
    u8 enemy[ENM_VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44 / 0xC60: the place it is walking to (Enemy.goalPos) */
    u8 padC50[VER(0xD14 - 0xC50, 0xD2C - 0xC6C)];
    Vec3 home;              /* 0xD14 / 0xD2C: a spot it goes back to */
    u8 padD20[0xD4C - 0xD20];
    s16 homeYaw;            /* 0xD4C / 0xD64 */
    u8 padD4E[0xD54 - 0xD4E];
    s16 stuckFrames;        /* 0xD54 / 0xD6C: how long it has not got on (count_frames_in_same_cell) */
    u8 padD56[VER(0xD58 - 0xD56, 0xD74 - 0xD6E)];
    f32 leap[3];            /* 0xD58 / 0xD74: how far its leap takes it a frame, as it faces */
} ThanatosRecord;

/* How Thanatos goes after someone (its two chase steps). */
#define CHASE_NODE_NEAR 100.0f      /* this close to a route point it takes the next one */
#define CHASE_NODE_TICKS 600        /* ... and at the latest after so many 60ths of a second (10 seconds) */
#define CHASE_STUCK_FRAMES 30       /* ... or when it has not got on for so many frames */
#define CHASE_STRIKE_RANGE 170.0f   /* a player this close can be struck at */
#define CHASE_STRIKE_ANGLE 0x4718   /* ... within this angle */

/* Its motions in the two chase steps (Thanatos_SetMotion). */
#define THANATOS_MOTION_WALK 3
#define THANATOS_MOTION_RUN 4
#define THANATOS_MOTION_RUN_STOP 5
#define THANATOS_MOTION_LEAP 6
#define THANATOS_MOTION_TURN_ROUND 7

#endif

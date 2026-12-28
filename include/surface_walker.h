/* BOTH GAMES | include > surface_walker.h */
#ifndef SURFACE_WALKER_H
#define SURFACE_WALKER_H

#include "common.h"
#include "ver.h"

/* The own part of the record of an enemy that walks on walls and ceilings (the licker and the giant spider), from
   where the shared Enemy leaves each type its own use. */
typedef struct {
    u8 enemy[ENM_VER(0xD00, 0xD18)];
    f32 normal[3];      /* 0xD00 / 0xD18: the way the surface it holds on to faces */
    f32 hit[3];         /* 0xD0C / 0xD24: the point on it */
    f32 tilt[4];        /* 0xD18 / 0xD30: the quaternion that turns it to stand on it */
    f32 ceiling;        /* 0xD28 / 0xD40: the height of the room's ceiling */
    f32 floorY;         /* 0xD2C / 0xD44: the height of the floor under it */
} SurfaceWalker;

/* The licker's step (of action 1) that carries it over to another surface: Licker_ChangeSurfaceStep. */
#define LICKER_STEP_CHANGE_SURFACE VER(15, 12)

/* What it stands on (Enemy.posture). */
#define SURFACE_FLOOR 0
#define SURFACE_WALL 1
#define SURFACE_CEILING 2

/* Steering off a surface: how far ahead it looks (times its size, and doubled), and how far to the side of its surface
   the second look is. */
#define STEER_LOOK_AHEAD 101.0f
#define STEER_SIDE 20.0f
#define SURFACE_CLIMBABLE 0x100000  /* the surface flag of walls that such an enemy can hold on to */

#endif

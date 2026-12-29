/* BOTH GAMES | include > scripts_12_f1_decls.h */
#ifndef SCRIPTS_12_F1_DECLS_H
#define SCRIPTS_12_F1_DECLS_H

#include "ver.h"
#include "common.h"
#include "motionm.h"
#include "thing.h"
#include "cri/adxb.h"

/* Its jumps: what its speed gains a frame, its speed, the camera's shake as it lands and its route step (as
   Enemy_StepToWaypoint keeps it). */
typedef struct {
    u8 pad0[0xCC];
    f32 accel[3];           /* 0xCC */
    u8 padD8[ENM_VER(0xD58, 0xD74) - 0xD8];
    f32 vel[3];             /* 0xD58 / 0xD74 */
    u8 padD64[0xD6D - 0xD64];
    u8 cameraShake;         /* 0xD6D / 0xD89: 1 starts three jolts of the camera (Actor_StepCameraSequence) */
    u8 padD6E;
    u8 step;                /* 0xD6F / 0xD8B */
} LeapsView;

extern s8 D_0023B3B8[4];

extern void (*adxb_pl2_exec_func)(AdxbObj *obj, int v, short *src, short *dst);

extern s16 D_0070956A[];

extern f32 D_0023C020;

extern f32 D_0023C01C;

extern f32 D_0023C018;

/* The next point of its route. */
typedef struct {
    u8 pad0[ENM_VER(0xC44, 0xC60)];
    Vec3 goal;              /* 0xC44 / 0xC60 */
} RouteGoalView;

extern s16 D_00709522[];


void Enemy_StepToWaypoint(Thing *t);
void Player_LeaveRoomTemporarily(DrawObjFull *p);

#endif

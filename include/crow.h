/* BOTH GAMES | include > crow.h */
#ifndef CROW_H
#define CROW_H

#include "common.h"
#include "object.h"
#include "thing.h"

/* The crow's steps that other files of the crow call. */

/* from crow.c */
void Crow_MoveByMotionStep(Thing *t);
void Crow_StartStepTimers(Thing *t);

/* from crow_motion_and_next_step.c */
void Crow_SetMotion(Thing *t, s32 motion, f32 start);
void Crow_ChooseNextMoveStep(Thing *t);
void Crow_TakeOffOrChooseNextStep(Thing *t);
void Crow_StartAction(Thing *t, s32 act, s32 step);

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[4];
            u8 ceilingClamp;    /* 0x04 */
            u8 pad5[0x9A - 0x05];
            s16 turnStep;       /* 0x9A */
            s16 prevTurnStep;   /* 0x9C */
            u8 pad9E[0xCC - 0x9E];
            f32 climbVec[3];    /* 0xCC */
            u8 padD8[ENM(0xBA5) - 0xD8];
            u8 noFloor;         /* 0xBA5 */
            u8 padBA6[0xBE8 - 0xBA6];
            u8 prevAct0;        /* 0xBE8 */
            u8 prevAct1;        /* 0xBE9 */
            u8 padBEA[0xC82 - 0xBEA];
            u8 skipRootMotion;  /* 0xC82 */
            u8 padC83[0xD10 - 0xC83];
            f32 groundY;        /* 0xD10 */
            f32 padD14;
            f32 savedPos[3];    /* 0xD18 */
            s16 avoidTimer;     /* 0xD24 */
            u8 padD26;
            u8 lostTarget;      /* 0xD27 */
        };
    };
} CrowChaseFlyView;

typedef struct {
    union {
        Thing e;
        struct {
            u8 pad0[4];
            u8 ceilingClamp;    /* 0x04 */
            u8 pad5[0x98 - 0x05];
            s16 pitchStep;      /* 0x98 */
            u8 pad9A[0xCC - 0x9A];
            f32 accel[3];       /* 0xCC */
            u8 padD8[0x115 - 0xD8];
            u8 hitOff;          /* 0x115 */
            u8 pad116[ENM(0xC82) - 0x116];
            u8 skipRootMotion;  /* 0xC82 */
            u8 padC83[0xD00 - 0xC83];
            f32 speed[3];       /* 0xD00 */
        };
    };
} CrowDiveView;

void Crow_PeckGrabbedPlayer();

#endif

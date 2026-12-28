/* BOTH GAMES | include > pose_works_rise_and_fall_decls.h */
#ifndef POSE_WORKS_RISE_AND_FALL_DECLS_H
#define POSE_WORKS_RISE_AND_FALL_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    f32 x, y, z, w;
} Vec4L;

typedef struct {
    s8 active;
    s8 visible;
    u8 pad2[3];
    u8 turn;            /* 0x05 */
    u8 pad6[2];
    u8 state;           /* 0x08 */
    u8 pad9[2];
    u8 landedSpecial;   /* 0x0B */
    s16 timer;          /* 0x0C */
    u8 padE[0x28 - 0xE];
    DrawObjFull *owner; /* 0x28 */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];         /* 0x38 */
    u8 pad44[0x90 - 0x44];
    s16 angleX;         /* 0x90 */
    s16 heading;        /* 0x92 */
    s16 angleZ;         /* 0x94 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0xC0 */
    f32 accel[3];       /* 0xCC */
    u8 padD8[0x115 - 0xD8];
    u8 flags;           /* 0x115 */
    u8 hit;             /* 0x116 */
    u8 pad117[0x170 - 0x117];
    f32 floor;          /* 0x170 */
    u8 pad174[0x1AC - 0x174];
    Vec4L boxA;         /* 0x1AC */
    Vec4L boxB;         /* 0x1BC */
} ThrownItemWork;

extern f32 D_006D5520[];
extern f32 D_006D5540[];
extern f32 D_006D5560[];
extern f32 D_006D5590[];
extern f32 D_006D55C0[];
extern f32 D_006D5530[];
extern f32 D_006D5550[];
extern f32 D_006D5578[];
extern f32 D_006D55A4[];
extern f32 D_006D55D8[];
#endif

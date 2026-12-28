/* FILE 2 ONLY | include > char_tilt_to_ground_f2.h */
#ifndef CHAR_TILT_TO_GROUND_F2_H
#define CHAR_TILT_TO_GROUND_F2_H

#include "common.h"
#include "vu0.h"

/* A character, as far as how it lies. */
typedef struct {
    u8 unk0[2];
    u8 type;            /* 0x02 */
    u8 unk3[0x38 - 3];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x50 - 0x44];
    f32 mtx[16];        /* 0x50 */
    s16 pad90;          /* 0x90 */
    s16 turn;           /* 0x92 */
    u8 unk94[0xA8 - 0x94];
    f32 axis[4];        /* 0xA8 */
    u8 unkB8[0x178 - 0xB8];
    f32 floorNormal[4]; /* 0x178 */
    u8 u188[0x544 - 0x188];/* 0x188 */
    s16 actionFlags;    /* 0x544 */
    u8 u546[0xBA8 - 0x546];/* 0x546 */
    f32 tilt;           /* 0xBA8 */
    f32 tiltStep;       /* 0xBAC */
    u8 uBB0[8];         /* 0xBB0 */
    s32 status;         /* 0xBB8 */
} TiltedBody;

extern const Vec3 D_006DEC28;
extern const Vec3 D_006DEC38;
extern const Vec3 D_006DEC48;
extern const Vec3 D_006DEC58;
extern f32 D_002492C0;
extern f32 D_002492E0;

f32 Coll_GetFloorHeight(f32 *, u8 *, s32);
f32 Angle_Cos16(s16);

s32 Char_TiltToGround(TiltedBody *o);

#endif

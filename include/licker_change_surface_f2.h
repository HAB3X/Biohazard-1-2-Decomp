/* FILE 2 ONLY | include > licker_change_surface_f2.h */
#ifndef LICKER_CHANGE_SURFACE_F2_H
#define LICKER_CHANGE_SURFACE_F2_H

#include "common.h"
#include "gamma_hunter_f1.h"

/* A licker, as far as the surface it is on. */
typedef struct {
    u8 thing[0xA8];     /* 0x00 */
    f32 fall[3];        /* 0xA8 */
    u8 padB4[0xD8 - 0xB4];/* 0xB4 */
    f32 move[3];        /* 0xD8 */
    f32 push[3];        /* 0xE4 */
    u8 padF0[0x115 - 0xF0];/* 0xF0 */
    u8 unk115;
    u8 pad116[0x1E8 - 0x116];/* 0x116 */
    f32 unk1E8;
    u8 pad1EC[0xB99 - 0x1EC];/* 0x1EC */
    u8 unkB99;
    u8 padB9A[0xD18 - 0xB9A];/* 0xB9A */
    f32 normal[3];      /* 0xD18 */
    u8 padD0C[0xD30 - 0xD24];/* 0xD24 */
    f32 tilt[4];        /* 0xD30 */
    u8 padD28[0xD2C - 0xD28];/* 0xD40 */
    f32 floorY;         /* 0xD44 */
    s16 unkD30;
    s8 unkD32;
} LickerSurface;

void Quat_AlignToAxis(f32 *q, f32 *v, s8 mode);
void Licker_SetMotionF2(Thing *t, s32 motion, f32 start);
void Licker_SnapToSurface(Thing *t);
void Licker_RestoreStepMotion(Thing *t, s8 kind);

void Licker_ChangeSurfaceStep(Thing *t);

#endif

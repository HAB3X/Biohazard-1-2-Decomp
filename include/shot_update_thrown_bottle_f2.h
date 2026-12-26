/* FILE 2 ONLY | include > shot_update_thrown_bottle_f2.h */
#ifndef SHOT_UPDATE_THROWN_BOTTLE_F2_H
#define SHOT_UPDATE_THROWN_BOTTLE_F2_H

#include "common.h"
#include "object.h"
#include "vu0.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} SphereRow;

typedef struct {
    u8 unk0[0xD0A];
    u8 seed;
} BottleOwner;

/* A thrown bottle or a piece of one. */
typedef struct {
    u8 unk0[5];
    u8 index;           /* 0x05 */
    u8 unk6[2];
    u8 act[4];          /* 0x08 */
    s16 timer0;         /* 0x0C */
    u8 unkE[0x28 - 0xE];
    BottleOwner *owner; /* 0x28 */
    u8 unk2C[0xC];
    f32 pos[3];         /* 0x38 */
    u8 unk44[0x4C];
    s16 rot[4];         /* 0x90 */
    u8 unk98[0x28];
    f32 vel[3];         /* 0xC0 */
    f32 accel[3];       /* 0xCC */
    u8 unkD8[0x115 - 0xD8];
    u8 contactFlags;    /* 0x115 */
    u8 touched;         /* 0x116 */
    u8 unk117[0x170 - 0x117];
    f32 floorY;         /* 0x170 */
    u8 unk174[0x1AC - 0x174];
    SphereRow sphere;        /* 0x1B0 */
    SphereRow prevSphere;    /* 0x1C0 */
} ThrownBottle;

extern f32 D_006D5520[];
extern f32 D_006D5530[];
extern f32 D_006D5540[];
extern f32 D_006D5550[];
extern f32 D_006D5560[];
extern f32 D_006D5578[];
extern f32 D_006D5590[];
extern f32 D_006D55A4[];
extern f32 D_006D55C0[];
extern f32 D_006D55D8[];
extern u8 gFrameStep;

void Sound_StartFromBank();
void Effect_SpawnThrownLiquid();
void Shot_HideAndFree();
void Actor_AddRotatedVelocity();
f32 Coll_GetFloorHeight(f32 *p, u8 *kind, s32 want);

void Shot_UpdateThrownBottle(ThrownBottle *b);

#endif

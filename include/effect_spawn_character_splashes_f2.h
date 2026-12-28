/* FILE 2 ONLY | include > effect_spawn_character_splashes_f2.h */
#ifndef EFFECT_SPAWN_CHARACTER_SPLASHES_F2_H
#define EFFECT_SPAWN_CHARACTER_SPLASHES_F2_H

#include "common.h"
#include "vu0.h"
#include "effect.h"

/* A point. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} WetPoint;

/* Where each bone was, and how long until its next splash. */
typedef struct {
    WetPoint prev[11];        /* 0x00 */
    s8 waitA[11];       /* 0x84 */
    s8 waitB[12];       /* 0x8F */
} WaterMarks;

/* A bone that makes splashes, between which heights, and the push of the splash. */
typedef struct {
    s32 bone;           /* 0x00 */
    f32 lo;             /* 0x04 */
    f32 hi;             /* 0x08 */
    WetPoint vel;             /* 0x0C */
} WaterBone;

/* Who walks in the water. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 unk2[0x32];
    struct {
        u8 unk0[0x820];
        Mat44 *bones[1];    /* 0x820 */
    } *model;           /* 0x34 */
    WetPoint pos;       /* 0x38 */
} WadingBody;

/* The effect that watches the bones. */
typedef struct {
    u8 unk0[4];
    u8 set;             /* 0x04 */
    u8 unk5[3];
    u8 act;             /* 0x08 */
    u8 unk9[0x24 - 9];
    WadingBody *who;         /* 0x24 */
    u8 unk28[0x114 - 0x28];
    WaterMarks st;         /* 0x138 */
} WaterEffect;

/* The first bone of a set, and how many. */
typedef struct {
    s8 first;
    s8 n;
} WaterBoneSet;

extern WaterBoneSet D_0071A7F0[];
extern WaterBone D_0071A370[];
extern WetPoint D_0071A790[];
extern u8 D_006DE4B6[];
extern u8 D_006DE4B3[];
extern u16 D_0049010A[];

s32 Effect_Free();
f32 Coll_GetFloorHeight();
f32 Math_SafeSqrt(f32);
u16 random_number();
void Effect_SetDefaultTint();
Obj250L *Effect_Spawn();
void Effect_UpdateSimple();

void Effect_SpawnCharacterSplashes(WaterEffect *e);

#endif

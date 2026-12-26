/* FILE 2 ONLY | include > shot_fly_straight_f2.h */
#ifndef SHOT_FLY_STRAIGHT_F2_H
#define SHOT_FLY_STRAIGHT_F2_H

#include "common.h"
#include "vu0.h"
#include "clearbytes.h"

typedef struct {
    u8 unk0;
    u8 flags;           /* 0x01 */
    u8 what;            /* 0x02 */
    u8 who[4];          /* 0x03 */
} StraightShotTouch;

typedef struct {
    u8 unk0[5];
    u8 weapon;          /* 0x05 */
    u8 unk6[2];
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    u8 unkE[0x38 - 0xE];
    Vec3 pos;           /* 0x38 */
    Vec3 before;        /* 0x44 */
    f32 mtx[4][4];      /* 0x50 */
    u8 unk90[0xF0 - 0x90];
    f32 speed;          /* 0xF0 */
    u8 unkF4[0x114 - 0xF4];
    StraightShotTouch touch;    /* 0x118 */
    u8 unk11B[0x188 - 0x11B];
    u8 unk188;
} StraightShot;

typedef struct {
    u8 weapon;          /* 0x00 */
    u8 next;            /* 0x01 */
    u8 sound;           /* 0x02 */
} ShotNext;

extern ShotNext D_006D5610[];

void Effect_NewFollowing1A();
void route_packed_sound_byte();
void Sound_StartFromBank();
void Light_SpawnWhiteAt();
void Shot_HideAndFree();

void Shot_FlyStraightThenReplace(StraightShot *w);

#endif

/* FILE 2 ONLY | include > room_light_colour_f2.h */
#ifndef ROOM_LIGHT_COLOUR_F2_H
#define ROOM_LIGHT_COLOUR_F2_H

#include "common.h"
#include "effect.h"
#include "game_types.h"

/* A key of a curve. */
typedef struct {
    s16 a;
    s16 b;
} LightKey;

/* What a light does. */
typedef struct {
    u8 unk0[8];
    LightGroup *groups; /* 0x08 */
    LightPart *parts;   /* 0x0C */
    LightKey *keys;     /* 0x10 */
    u8 unk14[0x18 - 0x14];
    s32 unk18;
} RoomLightRun;

/* A light of the room. */
typedef struct {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 unk2[6];
    u8 state;           /* 0x08 */
    u8 step;            /* 0x09 */
    u8 unkA[0x28];
    u8 group;           /* 0x32 */
    u8 unk33[0x15D];
    f32 bright;         /* 0x190 */
    f32 shine;          /* 0x194 */
    u8 unk198[0x5C];
    RoomLightRun *def;      /* 0x1F4 */
    s32 unk1F8;
    u8 unk1FC[3];
    s8 slot;            /* 0x1FF */
    u8 unk200[8];
    f32 col[4];         /* 0x208 */
} RoomLightFx;

extern s16 D_003134A0[8], D_003134AC[8];
extern f32 D_003134C0[4], D_003134B4[4];
extern u32 D_003B31F0[];

void Effect_StepKeyedChannel();

void ColorProg_TickGlobal(Obj250L *p0);

#endif

/* FILE 2 ONLY | include > room_light_colour_f2.h */
#ifndef ROOM_LIGHT_COLOUR_F2_H
#define ROOM_LIGHT_COLOUR_F2_H

#include "common.h"
#include "effect.h"
#include "game_types.h"
#include "scene.h"

/* What a light does. */
typedef struct {
    u8 unk0[8];
    LightGroup *groups; /* 0x08 */
    LightPart *parts;   /* 0x0C */
    void *keys;         /* 0x10 */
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
    u8 group;           /* 0x32: its row of groups, plus 1; 0 for none */
    u8 unk33[0x15D];
    f32 bright;         /* 0x190: times its colour, for the ambient colours and the near lights */
    f32 shine;          /* 0x194: times its colour, for the main light */
    u8 unk198[0x5C];
    RoomLightRun *def;      /* 0x1F4 */
    s32 unk1F8;
    u8 unk1FC[3];
    s8 slot;            /* 0x1FF: its place in the room's list */
    u8 unk200[8];
    f32 col[4];         /* 0x208 */
} RoomLightFx;

extern s32 D_003AEF70[];        /* one bit for each colour light that is on, by its place in the room's list */

void Effect_StepKeyedChannel();

void ColorProg_TickGlobal(Obj250L *p0);

#endif

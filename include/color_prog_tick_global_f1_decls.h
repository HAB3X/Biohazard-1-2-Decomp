/* FILE 1 ONLY | include > color_prog_tick_global_f1_decls.h */
#ifndef COLOR_PROG_TICK_GLOBAL_F1_DECLS_H
#define COLOR_PROG_TICK_GLOBAL_F1_DECLS_H

#include "common.h"
#include "effect.h"
#include "game_types.h"

/* The coloured lights of a room (ColorProg_TickGlobal), in both games. */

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
    f32 bright;         /* 0x190: the strength of most of its colours */
    f32 shine;          /* 0x194: the strength of the colour at SceneLights.unk304 */
    u8 unk198[0x5C];
    RoomLightRun *def;      /* 0x1F4 */
    s32 unk1F8;
    u8 unk1FC[3];
    s8 slot;            /* 0x1FF: its bit in the light mask D_003AEF70 */
    u8 unk200[8];
    f32 col[4];         /* 0x208 */
} RoomLightFx;

extern s32 D_003AEF70[];    /* a bit per light that is on */

void Effect_StepKeyedChannel();

#endif

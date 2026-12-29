/* BOTH GAMES | include > room_lights.h */
#ifndef ROOM_LIGHTS_H
#define ROOM_LIGHTS_H

#include "common.h"

/* A light's colours, place, falloff and reach: what a preset holds and a light takes from byte 4 on. */
typedef struct {
    f32 color[4];       /* 0x00 */
    f32 colorB[4];      /* 0x10: its second colour */
    f32 pos[3];         /* 0x20 */
    f32 falloff;        /* 0x2C: 0 is off */
    f32 reach;          /* 0x30 */
} LightDef;             /* 0x34 */

/* A light of the room: one entry of either list of 64 (D_007131A0, D_007123A0). */
typedef struct {
    u8 on;              /* 0x00 */
    u8 group;           /* 0x01: the part of the room it lights (the floor's sub-kind), 0 any */
    u8 kind;            /* 0x02: (the second set) 0 point, 2 off, 3/4 ... */
    u8 pad3;
    f32 color[4];       /* 0x04: from here on as LightDef */
    f32 colorB[4];      /* 0x14 */
    f32 pos[3];         /* 0x24 */
    f32 falloff;        /* 0x30 */
    f32 reach;          /* 0x34 */
} RoomLight;            /* 0x38 */

/* A key of a cutscene's light: how the light is at a frame of the scene. */
typedef struct LightKey {
    u8 unk0;
    s8 lit;             /* 0x01: 0 the light has no falloff (off) */
    u16 time;           /* 0x02: its frame, 0xFFFF after the last */
    s16 flags;          /* 0x04 */
    s16 list;           /* 0x06: which of the light's two lists of keys it is for */
    Vec3 pos;           /* 0x08 */
    Vec3 bend;          /* 0x14: the point the way to the next key bends towards */
    f32 reach;          /* 0x20 */
    u8 colorA[4];       /* 0x24 */
    u8 colorB[4];       /* 0x28 */
    f32 falloff;        /* 0x2C */
} LightKey;             /* 0x30 */

/* One of a room's light sets: lights a room script switches on and off together. */
typedef struct {
    u16 unk0;           /* 0x000: (non-zero: present) */
    u16 n;              /* 0x002: how many lights */
#ifndef VERSION_F2
    u8 unk4[0x34];      /* 0x004 */
    u8 unk38[0x38];     /* 0x038 */
#endif
    LightDef entries[32]; /* 0x070 / 0x004 */
    u32 lit;            /* 0x6F0 / 0x684: the entries made lights */
} RoomSet;              /* 0x6F4 / 0x688 */

/* A light set as the room's light set file holds it. */
typedef struct {
    s32 unk0;
    s32 n;              /* 0x04 */
    u8 unk8[0x34];      /* 0x08 */
    u8 unk3C[0x38];     /* 0x3C */
    LightDef entries[1]; /* 0x74 */
} RoomSetDef;

extern LightKey *D_0035FE60[32][2];     /* per cutscene light: the key it starts from and the key it moves towards */
extern RoomLight *D_007122A0[32];       /* the cutscene lights */
extern RoomSet gRoomLightSets[4];

#endif

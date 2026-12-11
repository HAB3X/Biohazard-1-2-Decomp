#ifndef ACTOR_H
#define ACTOR_H

#include "common.h"

/* Game object shared by players and enemies (game overlay). Field names are
   guesses until more code is decompiled; offsets are what the code uses. */
typedef struct Actor {
    /* 0x000 */ u8 unk0[8];
    /* 0x008 */ u8 state;
    /* 0x009 */ u8 substate;
    /* 0x00A */ u8 unkA[0x38 - 0x0A];
    /* 0x038 */ Vec3 pos;
    /* 0x044 */ u8 unk44[0x80 - 0x44];
    /* 0x080 */ Vec3 prevPos;
    /* 0x08C */ u8 unk8C[0x9A - 0x8C];
    /* 0x09A */ u16 yaw;
    /* 0x09C */ u8 unk9C[0xD0 - 0x9C];
    /* 0x0D0 */ f32 wobbleVel;
    /* 0x0D4 */ f32 liftVel;
    /* 0x0D8 */ u8 unkD8[0x174 - 0xD8];
    /* 0x174 */ u8 groundFlag;
    /* 0x175 */ u8 unk175[0xBA3 - 0x175];
    /* 0xBA3 */ s8 unkBA3;
    /* 0xBA4 */ u8 unkBA4[0xBD4 - 0xBA4];
    /* 0xBD4 */ f32 unkBD4;
    /* 0xBD8 */ u8 unkBD8[0xC3C - 0xBD8];
    /* 0xC3C */ f32 unkC3C;
    /* 0xC40 */ u8 unkC40[0xD00 - 0xC40];
    /* 0xD00 */ u8 unkD00[0x18];
    /* 0xD18 */ u8 unkD18[0x10];
    /* 0xD28 */ f32 floorY;
    /* 0xD2C */ u8 unkD2C[4];
    /* 0xD30 */ Vec3 localOfs;
    /* 0xD3C */ u8 unkD3C[0xD58 - 0xD3C];
    /* 0xD58 */ s16 wobbleTimer;
} Actor;

#endif

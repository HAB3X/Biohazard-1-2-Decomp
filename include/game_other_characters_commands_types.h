/* BOTH GAMES | include > game_other_characters_commands_types.h */
#ifndef GAME_OTHER_CHARACTERS_COMMANDS_TYPES_H
#define GAME_OTHER_CHARACTERS_COMMANDS_TYPES_H

#include "common.h"

typedef struct {
    u8 pad0[1];
    s8 visible;             /* 0x001 */
    u8 pad2[6];
    u8 act[4];              /* 0x008: action, its step and sub-steps */
    u8 padC[0x38 - 0xC];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x92 - 0x44];
    s16 yaw;                /* 0x092 */
    u8 pad94[0xBA0 - 0x94];
    s32 flags;              /* 0xBA0: bit 19 keeps it from changing motion */
    u8 padBA4[0xFB7 - 0xBA4];
    u8 motion;              /* 0xFB7 */
    u8 unkFB8;              /* 0xFB8 */
    u8 padFB9[0xFCC - 0xFB9];
    s8 unkFCC;              /* 0xFCC */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 stage;               /* 0xFD2: which part of the route it is on */
    u8 padFD3[0xFF4 - 0xFD3];
    u16 unkFF4;             /* 0xFF4 */
    u8 padFF6[0x1124 - 0xFF6];
    f32 target[3];          /* 0x1124: the point it walks to */
} RouteNpc;

#endif

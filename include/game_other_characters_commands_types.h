/* BOTH GAMES | include > game_other_characters_commands_types.h */
#ifndef GAME_OTHER_CHARACTERS_COMMANDS_TYPES_H
#define GAME_OTHER_CHARACTERS_COMMANDS_TYPES_H

#include "ver.h"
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
    u8 pad94[CHR(0xBA0) - 0x94];
    s32 flags;              /* 0xBA0: bit 19 keeps it from changing way */
    u8 padBA4[CHR(0xFB7) - CHR(0xBA4)];
    u8 way;                 /* 0xFB7: how it moves: 0 stand, 1 walk, 0xD turn */
    u8 wayStep;             /* 0xFB8 */
    u8 padFB9[0xFCC - 0xFB9];
    s8 scriptKind;          /* 0xFCC: back to 0 once the way has ended */
    u8 padFCD[0xFD2 - 0xFCD];
    u8 stage;               /* 0xFD2: which part of the route it is on */
    u8 padFD3[0xFF4 - 0xFD3];
    u16 unkFF4;             /* 0xFF4 */
    u8 padFF6[0x1124 - 0xFF6];
    f32 target[3];          /* 0x1124: the point it walks to */
} RouteNpc;

#endif

/* BOTH GAMES | include > zombie_set_wait_f1_decls.h */
#ifndef ZOMBIE_SET_WAIT_F1_DECLS_H
#define ZOMBIE_SET_WAIT_F1_DECLS_H

#include "common.h"
#include "thing.h"

typedef struct {
    u8 pad0[4];
    u8 unk4;                /* 0x04 */
    u8 pad5[3];
    u8 act[4];              /* 0x08: action, its step and sub-steps */
    s16 unkC;               /* 0x0C: a second countdown */
    s16 timer;              /* 0x0E: frames to wait */
    u8 pad10[0x9A - 0x10];
    s16 unk9A;              /* 0x09A */
    u8 pad9C[0x544 - 0x9C];
    s16 hp;                 /* 0x544 */
    u8 pad546[VER(0xB9B, 0xB9B) - VER(0x546, 0x546)];
    u8 unkB9B;              /* 0xB9B */
    u8 padB9C[0xC2A - 0xB9C];
    u8 unkC2A;              /* 0xC2A */
} WaitThing;

#endif

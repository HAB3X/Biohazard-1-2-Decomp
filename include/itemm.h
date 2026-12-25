/* BOTH GAMES | include > itemm.h */
#ifndef ITEMM_H
#define ITEMM_H

#include "common.h"
#include "inventory_ui_screen.h"

/* A character record as the item screen reads it (0x1100 bytes each, gPlayers). */
typedef struct InvChar {
    u8 pad000[0x3];
    u8 pad; /* 0x003: the controller the character is on */
    u8 pad004[0x8 - 0x4];
    u8 unk8; /* 0x008 */
    u8 unk9; /* 0x009 */
    u8 pad00A[0x48 - 0xA];
    u32 flags48; /* 0x048 */
    u8 pad04C[0x54B - 0x4C];
    u8 unk54B; /* 0x54B */
    u8 pad54C[0xBB0 - 0x54C];
    u8 unkBB0; /* 0xBB0 */
    u8 padBB1[0xC8C - 0xBB1];
    u8 unkC8C; /* 0xC8C */
    u8 padC8D[0xC94 - 0xC8D];
    u8 items[0x20]; /* 0xC94: the carried item ids, slot by slot */
    u8 unkCB4; /* 0xCB4 */
    u8 padCB5[0xD96 - 0xCB5];
    u16 unkD96; /* 0xD96 */
    u8 padD98[0x1100 - 0xD98];
} InvChar;

#endif

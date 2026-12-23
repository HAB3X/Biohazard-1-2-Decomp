/* BOTH GAMES | include > itemm.h */
#ifndef ITEMM_H
#define ITEMM_H

#include "common.h"
#include "inventory_ui_screen.h"

/* The item screen's input block: its step and the pad words (File 2 layout). */
typedef struct ItemMenuInput {
    u8 step; /* 0x0000 */
    u8 pad0001;
    u8 level; /* 0x0002: how many screens are stacked above the item screen */
    u8 pad0003[0x32C0 - 0x3];
    u16 pressed; /* 0x32C0 */
    u8 pad32C2[0x32C4 - 0x32C2];
    u16 repeated; /* 0x32C4 */
    u8 pad32C6[0x33BC - 0x32C6];
    u8 boxRow; /* 0x33BC: the highlighted row of the item box */
    u8 boxItem; /* 0x33BD: the highlighted carried item while the box is open */
    u8 pad33BE[0x33C0 - 0x33BE];
    s8 unk33C0; /* 0x33C0 */
} ItemMenuInput;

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

extern ItemMenuInput D_00720BE0;

#endif

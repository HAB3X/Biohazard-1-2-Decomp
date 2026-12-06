#ifndef NETWK_CNFWORK_H
#define NETWK_CNFWORK_H

#include "common.h"

/* File 2's work pointed to by gp 0x24B4E4: net_common_w (func_005C97B0 sets it), 0x194 bytes cleared by
   func_005C9770. Likely the network settings screen's: it copies the settings file in and out. */
typedef struct {
    u8 mode;                    /* 0x000 */
    u8 step;                    /* 0x001 */
    u8 unk2;                    /* 0x002: a countdown (func_005CA860) */
    u8 unk3;
    s16 unk4;                   /* 0x004: a countdown, or InetSys's status byte while connecting */
    u8 unk6[0xD - 0x6];
    u8 unkD;                    /* 0x00D */
    u8 unkE;                    /* 0x00E: bit 1 stops func_005C99A0's call */
    u8 unkF;
    u8 unk10;                   /* 0x010: passed to func_005C8890 */
    u8 unk11[0x28 - 0x11];
    u8 unk28;                   /* 0x028 */
    u8 unk29[0x79 - 0x29];
    u8 unk79;                   /* 0x079 */
    u8 unk7A[0x108 - 0x7A];
    s32 unk108;                 /* 0x108: func_005C97B0's step */
    u8 unk10C[0x158 - 0x10C];
    s32 unk158;                 /* 0x158 */
    u8 unk15C[4];
    u8 unk160;                  /* 0x160: 0x160 to 0x167 cleared by func_005CAC90 */
    u8 unk161;
    u8 unk162;
    u8 unk163;
    s32 unk164;
    s32 unk168;                 /* 0x168: func_005CAC90's argument */
    u8 unk16C[4];
    u8 *unk170;                 /* 0x170: the settings file being written */
    u8 *unk174;                 /* 0x174: the settings file being read */
    u8 *unk178;                 /* 0x178 */
    u8 unk17C[0x194 - 0x17C];
} NetCnfWork;

extern NetCnfWork *D_0024B4E4;
extern NetCnfWork net_common_w;

#endif

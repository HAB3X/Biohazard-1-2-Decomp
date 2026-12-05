#ifndef NETWK_WIDGET_H
#define NETWK_WIDGET_H
/* NETWK.BIN: the small screen objects func_00548050 hands out. Members are named by their offset. */
#include "common.h"

typedef struct NetWidget {
    u8 unk0;                    /* 0x00: set when in use */
    u8 unk1;                    /* 0x01: set when drawn */
    u8 unk2;                    /* 0x02 */
    s8 unk3;                    /* 0x03 */
    s8 unk4;                    /* 0x04 */
    u8 unk5[3];
    s8 unk8;                    /* 0x08 */
    s8 unk9;                    /* 0x09 */
    u8 unkA[2];
    void *unkC;                 /* 0x0C: its task */
    u8 unk10[0x22 - 0x10];
    s16 unk22;                  /* 0x22 */
    u8 unk24[2];
    s16 unk26;                  /* 0x26 */
    s16 unk28;                  /* 0x28 */
    u8 unk2A[0x30 - 0x2A];
    s32 unk30;                  /* 0x30 */
    s32 unk34;                  /* 0x34 */
} NetWidget;

#endif

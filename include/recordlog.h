#ifndef RECORDLOG_H
#define RECORDLOG_H

#include "common.h"

/* The record log: nodes of 0x18 bytes from a pool of 0x80. */
typedef struct RecordNode {
    struct RecordNode *next;    /* 0x00 */
    struct RecordNode *prev;    /* 0x04 */
    u32 time;           /* 0x08: frames played */
    u16 id;             /* 0x0C */
    u8 used;            /* 0x0E */
    s8 level;           /* 0x0F */
    u16 unk10;          /* 0x10 */
    u16 unk12;          /* 0x12 */
    u16 unk14;          /* 0x14 */
    u8 unk16[2];
} RecordNode;

extern RecordNode *D_0035E070[0x80];    /* the free ones */
extern s16 D_0023BD30;          /* free */
extern RecordNode *D_0023BD34;  /* last */
extern RecordNode *D_0023BD38;  /* first */

#endif

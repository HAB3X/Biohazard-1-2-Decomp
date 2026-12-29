/* FILE 2 ONLY | include > turning_part_f2.h */
#ifndef TURNING_PART_F2_H
#define TURNING_PART_F2_H

#include "common.h"
#include "vu0.h"

/* The task of a part of a room that turns while its timer runs. */
typedef struct {
    u8 unk0[4];
    u8 flags;           /* 0x04: 0x80 turns it the other way, with a sound; the rest the model's number */
    u8 flag;            /* 0x05: the flag that turns it */
    u8 part;            /* 0x06: which part of the room */
    u8 unk7;
    u8 step;            /* 0x08 */
    u8 unk9[3];
    s16 timer;          /* 0x0C */
    u8 unkE[0x30 - 0xE];
    Mat44 mtx;          /* 0x30 */
} TurningPart;

#endif

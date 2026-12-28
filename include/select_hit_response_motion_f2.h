/* FILE 2 ONLY | include > select_hit_response_motion_f2.h */
#ifndef SELECT_HIT_RESPONSE_MOTION_F2_H
#define SELECT_HIT_RESPONSE_MOTION_F2_H

#include "common.h"

/* A character, as far as how it was hit. */
typedef struct {
    u8 unk0[9];
    u8 act1;            /* 0x09 */
    u8 unkA[0x140-0xA];
    u8 side;            /* 0x140 */
    u8 unk141[2];
    u8 unk143;
    u8 unk144[0xC42-0x144];
    u16 lastHit;        /* 0xC42 */
} HitResponder;

extern u16 D_006F1730[][4][4];
extern u16 D_006F1770[][4][4];

void *memset(void *, s32, u32);
u16 random_number(s32);
s32 Char_LookUpMotionVariantEntry();

u16 select_hit_response_motion(HitResponder *o, u8 row);

#endif

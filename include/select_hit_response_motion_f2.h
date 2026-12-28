/* FILE 2 ONLY | include > select_hit_response_motion_f2.h */
#ifndef SELECT_HIT_RESPONSE_MOTION_F2_H
#define SELECT_HIT_RESPONSE_MOTION_F2_H

#include "common.h"
#include "object.h"

/* For a hit from the front and from behind, by strength: the ids to look up in the motion set, */
extern u16 D_006F1730[][4][4];
/* and the motions to play, in the same order. */
extern u16 D_006F1770[][4][4];

void *memset(void *, s32, u32);
u16 random_number(s32);
s32 Char_LookUpMotionVariantEntry();

u16 select_hit_response_motion(DrawObjFull *o, u8 back);

#endif

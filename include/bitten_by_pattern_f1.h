/* FILE 1 ONLY | include > bitten_by_pattern_f1.h */
#ifndef BITTEN_BY_PATTERN_F1_H
#define BITTEN_BY_PATTERN_F1_H

#include "motion_ref.h"
#include "object.h"

/* The character's motions when it was caught from the front and from behind, five for each motion group: caught, the
   two ways of being hurt, let go, and a fifth that no code asks for. */
extern MotRef gBittenFromFrontMotions[10];
extern MotRef gBittenFromBehindMotions[10];

/* Which of the two ways the character is hurt, time after time. */
extern u8 gBitePattern[];

s32 is_session_offline(void);
s32 is_session_submode_1_or_2(void);
s32 Char_IsInFrontOf(DrawObjFull *o, DrawObjFull *p, s8 how);
s16 Geom_HeadingTo(const f32 *from, const f32 *to);

#endif

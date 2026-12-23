/* BOTH GAMES | include > char_blend_two_motions_decls.h */
#ifndef CHAR_BLEND_TWO_MOTIONS_DECLS_H
#define CHAR_BLEND_TWO_MOTIONS_DECLS_H

#include "common.h"
#include "motion_ref.h"

void Char_ApplyMotionRef(DrawObjFull *o, MotRef *ref, f32 a, f32 b);

#ifdef VERSION_F2
/* One enemy kind's blood drip: the bone it drips from, its first drip effect of four, how long a drop lasts, and the
   least wait before the next. */
typedef struct {
    u8 bone;
    u8 first;
    u8 dur;
    u8 wait;
} BloodDrip;

extern BloodDrip D_00719C80[4];     /* by kind: 0, 2, 0x16, 0x21 */
extern Vec3 D_00719BA0[];           /* the drip effects' offsets */
extern s16 D_00719C60[];
#endif

#endif

/* FILE 2 ONLY | include > shove_copies_f2_decls.h */
#ifndef SHOVE_COPIES_F2_DECLS_H
#define SHOVE_COPIES_F2_DECLS_H

#include "common.h"
#include "motion_ref.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Effect_HitOnRandomBodyPart();
extern MotRef gShoved2Motions[]; /* each copy has its own motion table */

#endif

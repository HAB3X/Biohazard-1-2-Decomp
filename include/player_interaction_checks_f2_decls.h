/* FILE 2 ONLY | include > player_interaction_checks_f2_decls.h */
#ifndef PLAYER_INTERACTION_CHECKS_F2_DECLS_H
#define PLAYER_INTERACTION_CHECKS_F2_DECLS_H

#include "common.h"

f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);
u8 Char_GetSideOfRange(Thing *t, DrawObjFull *to, u32 width);
s32 Char_IsBusyForItem(DrawObjFull *o, u8 what);

#endif

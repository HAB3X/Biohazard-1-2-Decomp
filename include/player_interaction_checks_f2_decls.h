/* BOTH GAMES | include > player_interaction_checks_f2_decls.h */
#ifndef PLAYER_INTERACTION_CHECKS_F2_DECLS_H
#define PLAYER_INTERACTION_CHECKS_F2_DECLS_H

#include "common.h"

f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);
u8 func_0057B240(Thing *t, DrawObjFull *o, s32 range);
s32 Char_IsBusyForItem(DrawObjFull *o, u8 what);

#endif

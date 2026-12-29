/* FILE 1 ONLY | include > thanatos_pick_action_from_table_f1_decls.h */
#ifndef THANATOS_PICK_ACTION_FROM_TABLE_F1_DECLS_H
#define THANATOS_PICK_ACTION_FROM_TABLE_F1_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_0023C02C;
extern s16 D_0023C034;
extern s16 D_007094F0[8];
extern u8 gFrameStep;
extern u8 D_007092F0[][2][16][4];
s32 func_006D4380(Thing *t);
s32 func_006D2B30(Thing *t);
void or_primary_motion_track_flags_82(Thing *t);
void Enemy_StartMotionForSet(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
#endif

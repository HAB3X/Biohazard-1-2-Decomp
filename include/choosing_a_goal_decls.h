/* BOTH GAMES | include > choosing_a_goal_decls.h */
#ifndef CHOOSING_A_GOAL_DECLS_H
#define CHOOSING_A_GOAL_DECLS_H

#include "common.h"

extern u8 D_008534C0[];
void Room_QueueActorMessage(s32 type, s32 id, u8 *b, s32 player);
f32 flConvertStoR(u32 a);
#ifdef VERSION_F2
extern u8 D_00838CD0[][2][9];
/* chances in 100, by danger level: rows 0 and 1 to help (other, dying), row 2 to load a weapon */
extern s8 D_007F1EB0[][3];
u8 choose_partner_item_to_load(DrawObjFull *o);
s32 func_007EE0E0(DrawObjFull *o, u8 *p);
void func_006370E0(DrawObjFull *o, s32 a, s32 b);
#endif

#endif

/* FILE 1 ONLY | include > pair_turn_bone_by_timer_f1_decls.h */
#ifndef PAIR_TURN_BONE_BY_TIMER_F1_DECLS_H
#define PAIR_TURN_BONE_BY_TIMER_F1_DECLS_H

#include "common.h"
#include "thing.h"

#define PAIR_TIMER(o) ((o)->timer0)
extern f32 D_00239DE0;
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void Model_SetPartRotation(DrawObjFull *o, u8 k, s16 *r);
#endif

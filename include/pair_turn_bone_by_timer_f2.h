/* FILE 2 ONLY | include > pair_turn_bone_by_timer_f2.h */
#ifndef PAIR_TURN_BONE_BY_TIMER_F2_H
#define PAIR_TURN_BONE_BY_TIMER_F2_H

#include "common.h"
#include "object.h"
#include "options.h"
#include "actor_f2.h"

/* A character, as far as its motion group (its build) and its NPC model. */
typedef struct {
    u8 unk0[0xBB1];
    u8 motionGroup;     /* 0xBB1 */
    u8 unkBB2[0x16];
    u16 npcModel;       /* 0xBC8: an NPC's model + 1 */
} PairView;



DrawObjFull *Char_GetLinked(DrawObjFull *o);
void Model_SetPartRotation(DrawObjFull *t, u8 arg, s16 *k);

void Pair_TurnBoneByTimer(DrawObjFull *o);

#endif

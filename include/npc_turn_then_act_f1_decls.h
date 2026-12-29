/* FILE 1 ONLY | include > npc_turn_then_act_f1_decls.h */
#ifndef NPC_TURN_THEN_ACT_F1_DECLS_H
#define NPC_TURN_THEN_ACT_F1_DECLS_H

#include "common.h"
#include "thing.h"

s32 Npc_ClassifyTargetYaw(DrawObjFull *o, s16 ang, s16 w);
void Char_RunKindStep(DrawObjFull *o);
s32 check_action_button_for_local_player(DrawObjFull *o);
#endif

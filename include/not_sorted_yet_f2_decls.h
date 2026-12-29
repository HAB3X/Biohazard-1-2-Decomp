/* FILE 2 ONLY | include > not_sorted_yet_f2_decls.h */
#ifndef NOT_SORTED_YET_F2_DECLS_H
#define NOT_SORTED_YET_F2_DECLS_H

#include "common.h"
#include "thing.h"

s32 Npc_ClassifyTargetYaw(DrawObjFull *o, s16 ang, s16 w);

#define FB7_GOAL(o) VER((o)->goal, (o)->aiStep)

s32 check_action_button_for_local_player(DrawObjFull *o);

#define CHR_VER(f1, f2) (f2)

#endif

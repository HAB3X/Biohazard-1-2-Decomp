/* BOTH GAMES | include > npc_ways_decls.h */
#ifndef NPC_WAYS_DECLS_H
#define NPC_WAYS_DECLS_H

#include "common.h"
#include "thing.h"

s32 Npc_ClassifyTargetYaw(DrawObjFull *o, s16 ang, s16 w);

#define FB7_GOAL(o) VER((o)->goal, (o)->aiStep)

#endif

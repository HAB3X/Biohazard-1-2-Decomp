/* BOTH GAMES | include > npc_model_0x67_phase_decls.h */
#ifndef NPC_MODEL_0X67_PHASE_DECLS_H
#define NPC_MODEL_0X67_PHASE_DECLS_H

#include "common.h"
#include "object.h"
#include "game_types.h"

extern RouteSpot D_006FD8E0; /* the set place in room 0x16 that NPC model 0x67 walks to */
void Npc_WalkTo(Npc *n, f32 *to);
f32 Char_GetDistance(DrawObjFull *o, f32 *p);

#endif

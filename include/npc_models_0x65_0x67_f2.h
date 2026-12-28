/* FILE 2 ONLY | include > npc_models_0x65_0x67_f2.h */
#ifndef NPC_MODELS_0X65_0X67_F2_H
#define NPC_MODELS_0X65_0X67_F2_H

#include "common.h"
#include "vu0.h"
#include "npc.h"

extern Vec3 D_006FD8E0;     /* where NPC model 0x67 walks to in room 0x16 */

void Npc_WalkTo(Npc *n, f32 *at);
void Npc67_SaveToRecord();

#endif

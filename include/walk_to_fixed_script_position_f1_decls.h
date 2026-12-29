/* FILE 1 ONLY | include > walk_to_fixed_script_position_f1_decls.h */
#ifndef WALK_TO_FIXED_SCRIPT_POSITION_F1_DECLS_H
#define WALK_TO_FIXED_SCRIPT_POSITION_F1_DECLS_H

#include "common.h"
#include "npc.h"

extern Vec3 D_006FB850;     /* where it walks to first */
extern Vec3 D_006FB860;     /* and the goal after that */
f32 Char_GetDistance(void *a, void *b);
void Npc_WalkTo(Npc *n, f32 *pos);
void Npc_SendActionToOthers(Npc *n, u8 kind);
#endif

/* BOTH GAMES | include > hurt_step_dead_decls.h */
#ifndef HURT_STEP_DEAD_DECLS_H
#define HURT_STEP_DEAD_DECLS_H

#include "common.h"

extern u8 D_006D5818[];
extern u8 D_006D6E30[];
extern u8 D_006D6E40[];
extern u8 D_006D6E00[];
extern u8 D_006D6EB0[];
void Char_SendUpdate(DrawObjFull *o, u8 kind);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 start, f32 blend);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);

#endif

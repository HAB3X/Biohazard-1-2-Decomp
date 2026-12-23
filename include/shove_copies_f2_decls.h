/* BOTH GAMES | include > shove_copies_f2_decls.h */
#ifndef SHOVE_COPIES_F2_DECLS_H
#define SHOVE_COPIES_F2_DECLS_H

#include "common.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_007190A0[]; /* each copy has its own motion table */

#endif

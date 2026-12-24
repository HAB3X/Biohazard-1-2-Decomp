/* BOTH GAMES | include > hurt_decls.h */
#ifndef HURT_DECLS_H
#define HURT_DECLS_H

#include "common.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void request_random_actor_sound_variant(DrawObjFull *o);
void emit_actor_contact_effect_from_random_model_node_and_related_actor_candidate(DrawObjFull *o);
extern u8 D_006D6E90[];
#ifdef VERSION_F2
extern u8 D_007190E0[]; /* Char_StepShovedRandomSide's motions, as D_006D6E90 is Char_StepShoved's */
#endif
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);
s32 Motion_PassesFrame(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
void Effect_SpawnDoorBreak(u8 model);
void construct_positioned_dual_pool_transient(Thing *t, f32 *pos);
s8 Char_ChangeHealthIfOurs(DrawObjFull *o, s32 delta, s32 mode);
extern f32 kNineTenths;
extern u8 D_006D6E60[];
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode);
extern u8 D_006D6ED0[];

extern u8 D_0023A888[8];

void Effect_Spawn41AtActor(DrawObjFull *o);

extern u8 D_006D6E40[];

extern u8 D_00718F30[];

void Actor_ClearTrackRestartMarks(Actor *o);

#endif

/* BOTH GAMES | include > effect_starters_f2_decls.h */
#ifndef EFFECT_STARTERS_F2_DECLS_H
#define EFFECT_STARTERS_F2_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_006D54C8[];

extern f32 D_00239CB0;          /* 2 pi, the copy File 2 reads here */
s32 Char_StepToDoorSpot(DrawObjFull *o, u8 how);

extern u8 D_0023A7D0;

extern u8 D_0023A7D8;

s32 is_session_offline(void);

void EvFlag_PutAsOurs(s32 id, s32 on);

s32 flCalcTransVelocity(f32 t0, f32 t1, f32 *out, FlBone *b);

void start_actor_ce8_highbyte_increase(DrawObjFull *o, s32 a, s32 b);

#endif

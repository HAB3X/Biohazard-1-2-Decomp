/* FILE 1 ONLY | include > thanatos_attack_f1_decls.h */
#ifndef THANATOS_ATTACK_F1_DECLS_H
#define THANATOS_ATTACK_F1_DECLS_H

#include "common.h"
#include "thing.h"
#include "actor.h"

extern u8 D_0023B2C0[4];

extern u8 D_0023B2C8[4][2];

extern u8 D_0023B2A8[8];

extern s16 D_0023B2B8[4];

extern s16 D_0023B2B0[4];

s32 Enemy_IsInView(Actor *t, f32 *pos, u32 ang);

void Thanatos_SetTurnToPoint(Thing *t, Vec3 *p, s16 rate);

void Actor_ClearTrackRestartMarks(Actor *o);

s32 Thanatos_IsInStrikeFrames(Thing *t);

#endif

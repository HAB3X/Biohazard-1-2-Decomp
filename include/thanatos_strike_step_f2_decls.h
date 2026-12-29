/* FILE 2 ONLY | include > thanatos_strike_step_f2_decls.h */
#ifndef THANATOS_STRIKE_STEP_F2_DECLS_H
#define THANATOS_STRIKE_STEP_F2_DECLS_H

#include "common.h"
#include "thing.h"

extern u8 D_0024A2C8[4];
extern u8 *gThanatosTarget;
extern u8 D_0024A2D0[4][2];
extern u8 D_0023B2A8[8];
extern s16 D_0023B2B8[4];
extern s16 D_0023B2B0[4];
void Thanatos_SetMotion(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void Actor_ClearTrackRestartMarks(Actor *o);
s32 Enemy_IsInView(Actor *t, f32 *to, u32 range);
void Thanatos_SetTurnToPoint(Thing *t, Vec3 *p, s16 rate);
s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);
void Thanatos_ChooseNext(Thing *t);
s32 Thanatos_IsInStrikeFrames(Thing *t);
#endif

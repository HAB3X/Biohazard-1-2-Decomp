/* FILE 2 ONLY | include > player_46_f2_decls.h */
#ifndef PLAYER_46_F2_DECLS_H
#define PLAYER_46_F2_DECLS_H

#include "common.h"

extern s8 D_0038AE14[];
void Char_SendUpdate(DrawObjFull *o, u8 kind);
void func_0063AAE0(DrawObjFull *o);
s32 Char_ChangeVirusGauge(DrawObjFull *o, s32 amount, s8 mode);
void func_0063CA10(DrawObjFull *o);
s32 Char_AnswerHitByMotion(DrawObjFull *o);

void Effect_StartScaledAndTinted(s32 id, Mat44 *m, f32 *ofs, s16 life, f32 scale, f32 *tint);
extern ThingVec4 D_00750AE0; /* {0.7, 0.6, 0.5, 1}: Enemy_StartEffectAtFrame's tint, copied whole */

#endif

/* BOTH GAMES | include > push_and_scripted_paired_f1_decls.h */
#ifndef PUSH_AND_SCRIPTED_PAIRED_F1_DECLS_H
#define PUSH_AND_SCRIPTED_PAIRED_F1_DECLS_H

#include "common.h"

DrawObjFull *Char_GetLinked(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_ClearStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Char_SendUpdate(DrawObjFull *o, u8 kind);

#endif

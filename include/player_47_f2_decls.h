/* FILE 2 ONLY | include > player_47_f2_decls.h */
#ifndef PLAYER_47_F2_DECLS_H
#define PLAYER_47_F2_DECLS_H

#include "common.h"
#include "world_state.h"
#include "game_player_types.h"
#include "effect.h"

s32 Char_TakeMotionChange(DrawObjFull *o);
void Char_SaveStart(DrawObjFull *o);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
extern MotRec D_006DF0A0[];
extern MotRec D_006DF0C0[];

void Eff_StepBonePeriodicD0(Obj250L *fxIn);

#endif

/* BOTH GAMES | include > room_script_instructions_decls.h */
#ifndef ROOM_SCRIPT_INSTRUCTIONS_DECLS_H
#define ROOM_SCRIPT_INSTRUCTIONS_DECLS_H

#include "common.h"
#include "game_types.h"
#include "model_slot_curve.h"

extern s16 D_006D6800[];
extern PicRects D_006D6820;
DrawObjFull *Char_GetLinked(DrawObjFull *o);
void ModelSlot_TurnYByFixedCurve(TurnTask *t);
void TimerRunningBit_Clear(s32 n);
s32 Sprite2D_DrawTexRectScreen();

#endif

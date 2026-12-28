/* BOTH GAMES | include > char_step_use_hand_item_decls.h */
#ifndef CHAR_STEP_USE_HAND_ITEM_DECLS_H
#define CHAR_STEP_USE_HAND_ITEM_DECLS_H

#include "common.h"
#include "object.h"
#include "effect.h"

void *create_callback_task();
void tick_item_action_nine_task();
void Eff_StepBonePeriodicD0(Obj250L *fxIn);
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
s32 Item_RemoveFromRoomForActor();

void Char_StepUseHandItem(DrawObjFull *o);

#endif

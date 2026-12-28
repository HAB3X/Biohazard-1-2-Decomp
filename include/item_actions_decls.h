/* BOTH GAMES | include > item_actions_decls.h */
#ifndef ITEM_ACTIONS_DECLS_H
#define ITEM_ACTIONS_DECLS_H

#include "common.h"
#include "thing.h"
#include "actord.h"

extern u8 D_00389745[];         /* the step of the use in progress */
s32 Item_RemoveFromRoomForActor(DrawObjFull *o, u8 mode, s32 slot);

void Char_SaveStart();

s32 turn_actor_yaw_to_stick_heading(DrawObjFull *o);

void request_bank_zero_sound_event_three(void);
s16 Item_GetCombineKind(u8 first, u8 second);
u8 Item_FindPairAction(DrawObjFull *o, u8 *first, u8 *second);
void request_bank_zero_sound_event_zero(void);
s8 Item_Combine(u8 ia, u8 ib);
void play_bank_sound_default(s32 id, s32 bank);
void mark_own_items_changed(DrawObjFull *o);
void Char_TidyItems(DrawObjFull *o);
#endif

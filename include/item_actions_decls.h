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

#endif

/* BOTH GAMES | include > game_player_movement_decls.h */
#ifndef GAME_PLAYER_MOVEMENT_DECLS_H
#define GAME_PLAYER_MOVEMENT_DECLS_H

#include "common.h"

s32 check_action_button_for_local_player(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 Char_CheckNothingAfterCondition(DrawObjFull *o);
s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 Char_CheckTurnPressed(DrawObjFull *o, u8 dir);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
s32 Char_CheckConditionChange(DrawObjFull *o);

#endif

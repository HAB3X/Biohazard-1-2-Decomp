/* FILE 2 ONLY | include > game_phase_play_message_f2.h */
#ifndef GAME_PHASE_PLAY_MESSAGE_F2_H
#define GAME_PHASE_PLAY_MESSAGE_F2_H

#include "common.h"
#include "src/game/game_flow/room_change/game_phases.h"
#include "room_change_decls.h"

void RoomSounds_EndAndClearF2(void);
void update_flagged_player_objects(void);
s32 func_1BB080(void);
void func_34C200(void);
void Face_UpdateMotion(void);
void WeaponSound_LoadBank();
void Grid_ClearPushes(void);

void GamePhase_PlayMessage(void);

#endif

/* BOTH GAMES | include > game_game_flow_room_change_decls.h */
#ifndef GAME_GAME_FLOW_ROOM_CHANGE_DECLS_H
#define GAME_GAME_FLOW_ROOM_CHANGE_DECLS_H

#include "common.h"

s32 Map_IsBlocked(s32 unused);
u8 * ResultScreen_DecodeLine(s32 page, s32 line);
void ResultScreen_DrawCursor(void);
void SaveNotice_LoadPicture(void);
void Job_UnregisterDrawFunctions(void);
void Characters_StepMoveAll(void);
void update_active_player_contacts(void);
void Npcs_UpdateContacts(void);
void Enemies_UpdateContacts(void);
void run_active_jobs(void);
void Items_UpdateAll(void);
void func_00551FF0(void);
void Player_SendItemChanges(void);
void GameTask_Init(void);
void GamePhase_PlayMessage(void);

#endif

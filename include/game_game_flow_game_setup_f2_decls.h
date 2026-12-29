/* FILE 2 ONLY | include > game_game_flow_game_setup_f2_decls.h */
#ifndef GAME_GAME_FLOW_GAME_SETUP_F2_DECLS_H
#define GAME_GAME_FLOW_GAME_SETUP_F2_DECLS_H

#include "common.h"

extern u32 gCharacterCount;
void Scenario_LoadCharacterModels(void);
void Item_ReloadRoom(void);
void load_cockpit_pictures(void);
void request_voice_member(s32 slot, s32 n);

#endif

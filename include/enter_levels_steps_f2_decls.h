/* BOTH GAMES | include > enter_levels_steps_f2_decls.h */
#ifndef ENTER_LEVELS_STEPS_F2_DECLS_H
#define ENTER_LEVELS_STEPS_F2_DECLS_H

#include "common.h"

void create_modal_for_tagged_text(u8, void*);
s32 LobbyReq_EnterLevels(u16, u16, u16, void (*)());
void enter_screen_mode(s32);

#endif

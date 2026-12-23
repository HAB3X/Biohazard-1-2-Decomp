/* BOTH GAMES | include > connection_lost_steps_decls.h */
#ifndef CONNECTION_LOST_STEPS_DECLS_H
#define CONNECTION_LOST_STEPS_DECLS_H

#include "common.h"

void handle_logout_answer();
void go_to_screen_9(void);
void clear_lobby_avatar_slots(void);
#ifdef VERSION_F2
s32 read_boot_state_byte(void);
extern char **D_005DCD94[];
void LobbyPage_RequestReload(void);
void draw_overlay_pool_and_avatars(void);
void register_unique_render_callback_up(void (*)(void));
#endif

#endif

/* BOTH GAMES | include > lobby_server_connect_decls.h */
#ifndef LOBBY_SERVER_CONNECT_DECLS_H
#define LOBBY_SERVER_CONNECT_DECLS_H

#include "common.h"

s32 CpInetTcpGetStatus(s32, s16*);
s32 InetDnsGetIPAddress();
void LobbyToMcsInitSocket(s32);
void Mcs_SetSendCommand(NetSendWork *, s32);
void SetSendCategory(NetSendWork *, s32);
void start_game_from_lobby(void);
void SetSendStringData(NetSendWork *, u8 *, s32);
void SetSendCommandLen(NetSendWork *);
s32 CpInetTcpSend(s32, void *, s16);
void release_models_and_motion_caches(void);
void init_lobby_avatar_workspace(void);
void register_unique_render_callback_up(void (*)(void));
void draw_overlay_pool_and_avatars(void);
void Lobby_InitKeyboard(void);
void Lobby_LoadFontAndDictionary(void);
#ifdef VERSION_F2
extern u8 D_008B90AC[], gAccountList[];
#endif

#endif

/* BOTH GAMES | include > lobby_reload_f2_decls.h */
#ifndef LOBBY_RELOAD_F2_DECLS_H
#define LOBBY_RELOAD_F2_DECLS_H

#include "common.h"

void InetDisconnect_Start(void);
void register_lobby_texture_slots();
extern s8 D_00696DD0[];
extern u8 D_0062E237[];
extern u8 gBrowserStartUrl[];
s32 input_pressed(s32);
void FrontEnd_ClearFade(void);
void FlushCache(int);
void Browser_SetWorkArea();
extern u8 D_0024AEF8, gBrowserTopMode;

#endif

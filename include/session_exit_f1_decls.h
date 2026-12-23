/* BOTH GAMES | include > session_exit_f1_decls.h */
#ifndef SESSION_EXIT_F1_DECLS_H
#define SESSION_EXIT_F1_DECLS_H

#include "common.h"
#include "capcom/net_state.h"

extern NetDevice *CurDevice;
extern NetDevice DeviceWork[];
extern s32 SifRpcWork_buf[8];
void mcsls_run_game_move(void);
f32 CngNetTimeGet(void);
void mcsls_init();
void mcsls_critical_error(int code);
extern s8 InetGame[];

#endif

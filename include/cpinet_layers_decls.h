/* BOTH GAMES | include > cpinet_layers_decls.h */
#ifndef CPINET_LAYERS_DECLS_H
#define CPINET_LAYERS_DECLS_H

#include "common.h"

extern s8 tcp_delay_close_num[16];
s16 Ave_PppFinish(void);
s16 Ave_PppDisp(void);
s16 Ave_NdgInit(void);
s16 Ave_NdgFinish(void);
s16 Ave_NdgDisp(void);
s16 Ave_DhcpInit(void);
s32 Ave_DhcpRequestNb(s32 a, s32 b);
extern s32 Inet_interface_status[4];
extern s8 Initialized_flags[16];

#endif

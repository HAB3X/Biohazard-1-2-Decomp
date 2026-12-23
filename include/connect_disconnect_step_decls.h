/* BOTH GAMES | include > connect_disconnect_step_decls.h */
#ifndef CONNECT_DISCONNECT_STEP_DECLS_H
#define CONNECT_DISCONNECT_STEP_DECLS_H

#include "common.h"
#include "capcom/net_tcp.h"

extern NetMsgState InetSys;
extern NetDevice *CurDevice;
extern s8 MyEtherInitMode;
extern s32 MyGateway, MyIPAddr;
extern s32 gNetDhcpBuf[2];
extern NetConnInfo PppStatusv;
extern u8 ConnWork[0x2C];
extern s32 gConnSocket[];
extern char D_00234E40[];
int CpInetTcpClose(int *sock);
/* match: InetDisconnectAll was built against this declaration: it passes 0, which the function does not take. */
s16 CpInetPppFinish(s32 unused);
s16 CpInetNdgFinish(void);
s16 CpInetPppCleanup(void);
s16 CpInetNdgCleanup(void);
void InetDbgPrint(int level, int id, int flags, char *format, ...);
void *memset(void *dst, int c, unsigned int n);
int InetDisconnectAll(s8 *step, s16 *timer);

#endif

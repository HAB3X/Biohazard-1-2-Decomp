/* BOTH GAMES | include > net_connection_decls.h */
#ifndef NET_CONNECTION_DECLS_H
#define NET_CONNECTION_DECLS_H

#include "common.h"
#include "capcom/net_state.h"
#include "capcom/net_tcp.h"

extern NetDevice *CurDevice;
extern NetMsgState InetSys;
extern struct NetDialParam Ppp_dial_param;
extern NetDialArg Ppp_start_param;
extern NetModemCfg Ppp_serial_param;
extern NetDialCfg Ppp_open_param;
extern s16 Ppp_connection_param[8];
extern NetConnInfo PppStatusv;
extern s8 MyEtherInitMode;
extern u8 NdgNegoMode, PppRecognize;
extern u8 MyDialType;
extern s32 MyIPAddr, MyNetmask, MyGateway;
extern s32 gNetDhcpBuf[2];
extern s32 D_0023BC10; /* prot_01: the Ethernet interface's status word, which must not be 0 */
extern char MyDialOutline[], MyDialNumber[], MyUserName[], MyPassword[];
extern char D_00234E08[]; /* "": the dial prefix when MyDialOutline is empty */
int CpInetTcpInitialize(int devType, int driver);
int CpInetPppStart(NetDialArg *arg);
s32 CpInetPppGetStatus(NetConnInfo *o);
int _reset_dialtype(void);
int _reset_recognize(void);
int _decide_dialtype(void);
int InetDisconnectAll(s8 *step, s16 *timer);
/* match: prot_00 and prot_01 were built against these declarations, which differ from the functions' own: they test
   the s16 results without sign-extending them, and pass 0 to CpInetPppIfUp and CpInetNdgIfUp. */
int CpInetPppInitialize(void);
s32 CpInetPppIfUp(s32 unused);
int CpInetNdgInitialize(void);
int CpInetNdgPolling(void);
int CpInetNdgIfUp(s32 unused);
int CpInetDhcpInitialize(void);
int CpInetDhcpRequestNb(s32 a, s32 b);
int CpInetDhcpGetGateway(s32 *out);
void *strncpy(void *dst, const void *src, u32 n);
typedef struct HostEntry {
s8 name[256];
s32 addr;
} HostEntry;
extern HostEntry gNetHostCache[8];

int prot_02(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err);

#endif

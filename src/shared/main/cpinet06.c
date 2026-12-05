/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cpinet06.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
extern u8 Inet_device_change_flag[16];

extern s32 Inet_device_change_num[4];
extern s32 Inet_interface_problem_disable[4];
extern s32 Inet_interface_status[4];
extern s32 Inet_interface_problem_status[4];
extern s8 Initialized_flags[16];
extern s8 tcp_delay_close_num[16];
int Ave_SifBindRpc();
int Ave_SifUnBindRpc();
int Ave_TcpTerminate();
int Ave_DnsInit();
int Ave_DnsDisp();
int Ave_DnsGetTicket();
int Ave_DnsReleaseTicket();
int Ave_DnsLookUp();
int Ave_PppInit();
int Ave_PppSetOption();
int Ave_PppStatus();
int Ave_PppGetUsbDeviceId();
int Ave_PppFinish();
int Ave_PppDisp();
int Ave_NdgInit();
int Ave_Ifconfig();
int Ave_NdgStart();
int Ave_NdgPolling();
int Ave_Ifdown();
int Ave_DgGetOption();
int Ave_NdgFinish();
int Ave_NdgDisp();
int Ave_RouteAdd();
int Ave_RouteDel();
int Ave_DhcpInit();
int Ave_DhcpDisp();
int Ave_DhcpRequestNb();
int Ave_DhcpTimer();
int Ave_DhcpGetIfInfo();
int Ave_DhcpGetDns();
int Ave_DhcpGetGateway();
int Ave_DhcpReleaseNb();
int Ave_DgGetDeviceInfoNum();
int Ave_DgGetDeviceInfo();
int Ave_DgSelectDevice();
// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetPppFinish(void) {
    s16 r = Ave_PppFinish();

    Inet_interface_status[0] = 5;
    return r;
}
// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetPppCleanup(void) {
    s16 r = Ave_PppDisp();

    Initialized_flags[1] = 0;
    return r;
}
// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetNdgInitialize(void) {
    s16 r = Ave_NdgInit();

    Initialized_flags[2] = 1;
    return r;
}
int CpInetNdgSetConfig(int *cfg);
s16 CpInetNdgStart(s16 n);
// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetNdgPolling(void) {
    return Ave_NdgPolling();
}
int CpInetNdgIfUp(void);
int CpInetNdgIfDown(void);
int CpInetNdgGetStatus(int v);

// src: MH1 0x00236560
s16 CpInetNdgFinish(void) {
    s16 r = Ave_NdgFinish();

    Inet_interface_status[0] = 5;
    return r;
}

// src: MH1 0x00236590
s16 CpInetNdgCleanup(void) {
    s16 r = Ave_NdgDisp();

    Initialized_flags[2] = 0;
    return r;
}
s16 CpInetRouteAdd(void);
s16 CpInetRouteDel(void);
// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetDhcpInitialize(void) {
    s16 r = Ave_DhcpInit();

    Initialized_flags[6] = 1;
    return r;
}
int CpInetDhcpDispose(void);
// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetDhcpRequestNb(void) {
    return Ave_DhcpRequestNb();
}
s16 CpInetDhcpTimer(void);
s16 CpInetDhcpGetIfInfo(int a);
s16 CpInetDhcpGetDns(int a, int b);
// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetDhcpGetGateway(void) {
    return Ave_DhcpGetGateway();
}
s16 CpInetDhcpReleaseNb(int *a);
s16 CpInetDevChanged(int *n);
s16 CpInetDevGetStatus(int x, int y);
s16 CpInetDevSelect(void);

// src: MH1 0x002368B0
void CpInetTcpDelayCloseReset(void) {
    tcp_delay_close_num[0] = 0;
}

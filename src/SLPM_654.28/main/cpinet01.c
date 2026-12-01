/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cpinet01.c.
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

// src: MH1 0x00235260
int CpInetInitialize(void) {
    Inet_device_change_flag[0] = 0;
    Inet_device_change_num[0] = 0;
    Inet_interface_status[0] = 0;
    Inet_interface_problem_disable[0] = 0;
    Ave_SifBindRpc();
    return 0;
}
int CpInetTerminate(void);

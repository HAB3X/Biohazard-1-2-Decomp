/* CpInet: PPP, NDG and DHCP calls, each noting which layer is up.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cpinet06.c. */
#include "mh1/types.h"

extern s32 Inet_interface_status[4];

extern s8 Initialized_flags[16];

extern s8 tcp_delay_close_num[16];

int Ave_PppFinish();

int Ave_PppDisp();

int Ave_NdgInit();

int Ave_NdgPolling();

int Ave_NdgFinish();

int Ave_NdgDisp();

int Ave_DhcpInit();

int Ave_DhcpRequestNb();

int Ave_DhcpGetGateway();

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

// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetNdgPolling(void) {
    return Ave_NdgPolling();
}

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

// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetDhcpInitialize(void) {
    s16 r = Ave_DhcpInit();

    Initialized_flags[6] = 1;
    return r;
}

// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetDhcpRequestNb(void) {
    return Ave_DhcpRequestNb();
}

// src: MH1 (mh1-xbox cpinet06.c)
s16 CpInetDhcpGetGateway(void) {
    return Ave_DhcpGetGateway();
}

// src: MH1 0x002368B0
void CpInetTcpDelayCloseReset(void) {
    tcp_delay_close_num[0] = 0;
}

/* Network connection set-up: clearing the connection work, handing the lobby's socket to the game session, and
   starting the DNS resolver.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/boot/boot02.c. */
#include "mh1/types.h"

void *memset(void *, int, int);

int CpInetTcpGetOption(int, s32 *);

int CpInetTcpSetOption(int, s32 *);

int CpInetPppGetStatus(void *);

int atoi(const char *);

extern u8 InetSys[0x10];

extern u8 InetGame[0x14];

extern u8 InetBuf[0x1000];

extern u8 PppStatusv[0x14];

extern u8 ConnWork[0x2C];

extern s32 *CurDevice;

extern s32 D_0023BC30;

/* the first DNS server set by hand (0: none) */
extern s32 D_0023BC2C;

/* the second */
extern u8 D_0031FA70[0x100];

extern s8 D_0023BC38;

/* how the Ethernet address is got: 1 DHCP, 2 PPPoE, 0 fixed */
extern s32 D_0023BC08[2];

int CpInetPppGetDns();
short CpInetDhcpGetDns();
int CpInetDnsInitialize();
void InetDnsCacheInitialize();
void CpInetHttpResolvCacheInitialize();

/* Clears the network connection state and marks the socket as unset. */
// src: MH1 0x0022FE70
void InetConnectInitialize(void) {
    memset(InetSys, 0, 0x10);
    memset(InetGame, 0, 0x14);
    memset(InetBuf, 0, 0x1000);
    memset(PppStatusv, 0, 0x14);
    memset(ConnWork, 0, 0x2C);
    *(s32 *)(ConnWork + 4) = -1;
}

/* Stores the lobby's socket for the online session and sets its TCP options. */
// src: MH1 0x0022FF00
void LobbyToMcsInitSocket(s32 sock) {
    s32 opt[2];

    *(s32 *)(ConnWork + 4) = sock;
    CpInetTcpGetOption(*(s32 *)(ConnWork + 4), opt);
    opt[0] = 1;
    opt[1] = 0;
    CpInetTcpSetOption(*(s32 *)(ConnWork + 4), opt);
}

// src: MH1 0x0022FF50
#ifdef VERSION_F2
extern u8 D_0032CE82[];     /* File 2 keeps the counts after InetGame's two bytes apart */

/* Starts the online session after the lobby: reads the PPP status for modem devices and sets up the session. */
void LobbyToMcsInit(s8 a, s8 b, char *name) {
    *(s32 *)(PppStatusv + 8) = 0x1863C;
    switch (*CurDevice) {
    case 2:
    case 3:
        CpInetPppGetStatus(PppStatusv);
        break;
    default:
        break;
    }
    InetGame[0] = a;
    InetGame[1] = b;
    D_0032CE82[0] = 0;
    D_0032CE82[1] = 0;
    *(s16 *)(D_0032CE82 + 2) = 0;
    *(s16 *)(D_0032CE82 + 4) = 0;
    *(s16 *)(D_0032CE82 + 6) = 0;
    *(s16 *)(D_0032CE82 + 8) = 0;
    *(s16 *)(D_0032CE82 + 10) = 0;
    *(s16 *)(D_0032CE82 + 12) = 0;
    *(s16 *)(D_0032CE82 + 14) = 0;
    *(s16 *)(D_0032CE82 + 16) = *(s32 *)(PppStatusv + 8) / 100;
}
#else
/* Starts the online session after the lobby: reads the PPP status for modem devices and sets up the session. */
void LobbyToMcsInit(s8 a, s8 b, char *name) {
    *(s32 *)(PppStatusv + 8) = 0x1863C;
    switch (*CurDevice) {
    case 2:
    case 3:
        CpInetPppGetStatus(PppStatusv);
        break;
    default:
        break;
    }
    InetGame[0] = a;
    InetGame[1] = b;
    InetGame[2] = 0;
    InetGame[3] = 0;
    *(s16 *)(InetGame + 4) = 0;
    *(s16 *)(InetGame + 6) = 0;
    *(s16 *)(InetGame + 8) = 0;
    *(s16 *)(InetGame + 10) = 0;
    *(s16 *)(InetGame + 12) = 0;
    *(s16 *)(InetGame + 14) = 0;
    *(s16 *)(InetGame + 16) = 0;
    *(s16 *)(InetGame + 18) = *(s32 *)(PppStatusv + 8) / 100;
    atoi(name + 5);
}
#endif

/* Starts the DNS resolver with the servers set by hand, or else the ones PPP or DHCP gave. Monster Hunter's
   InetDnsSetAll (mh1-xbox netdev2_nm.c, a draft there), with Outbreak's address names for the globals. */
void InetDnsSetAll(void) {
    s32 out[6];
    s32 a2;
    s32 a0;
    s32 d1;
    s32 d2;

    a2 = 0;
    a0 = 0;
    if (CurDevice != 0) {
        if (D_0023BC30 == 0 || D_0023BC2C == 0) {
            switch (*CurDevice) {
            case 2:
                CpInetPppGetDns(out);
                a2 = out[2];
                a0 = out[3];
                break;
            case 1:
                switch (D_0023BC38) {
                case 2:
                    CpInetPppGetDns(out);
                    a2 = out[2];
                    a0 = out[3];
                    break;
                case 0:
                    break;
                case 1:
                    CpInetDhcpGetDns(D_0031FA70, D_0023BC08);
                    a2 = D_0023BC08[0];
                    a0 = D_0023BC08[1];
                    break;
                }
                break;
            }
        }
        d1 = D_0023BC30 != 0 ? D_0023BC30 : a2;
        d2 = D_0023BC2C != 0 ? D_0023BC2C : a0;
        CpInetDnsInitialize(D_0031FA70, d1, d2);
        InetDnsCacheInitialize();
        CpInetHttpResolvCacheInitialize();
    }
}

/* Returns 1: the network supervisor is always ready. */
s32 net_supervisor_ready_stub_001CCE30(void) {
    return 1;
}

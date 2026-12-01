// cc: mwcps2-3.0b52-030722 -O4,p
/* From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors; include/mh1/LICENSE): src/main/net/cpinet08.c.
   The functions below compile to the same bytes as Outbreak's. MH1's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH1's file is
   a declaration here. */

#include "mh1/types.h"
extern s32 Inet_interface_problem_disable[4];
extern s32 Inet_interface_status[4];
extern s32 Inet_interface_problem_status[4];
extern s8 Initialized_flags[16];
int Ave_SifCallRpcEnd();
int Ave_TcpInitialize();
int Ave_TcpOpen();
int Ave_GetOpt(s16, int, int, int);
int Ave_SetOpt(s16, int, int, int);
int Ave_TcpRecv();
int Ave_TcpSend();
int Ave_TcpClose();
int Ave_TcpAbort();
int Ave_TcpDelete();
int CpInetDevChanged();
int CpInetDhcpTimer();
int CpInetPppGetStatus();
void CpInetTcpDelayCloseReset(void);
int CpInetTcpNbCallEnd(void);
int common_error(int);

int CpInetInterfaceProblem(int kind, int dhcp);
int CpInetGetStatus(void);


/* Starts the TCP stack for the interface kind (1 ethernet, 2/3 modem / ppp) and provider; returns the Ave result. */
// src: MH1 0x002354C0
int CpInetTcpInitialize(int kind, int prov) {
    int r;

    switch (kind) {
    case 3:
    case 2:
        switch (prov) {
        case 5:
            r = (s16)Ave_TcpInitialize(0, 1);
            break;
        default:
            r = (s16)Ave_TcpInitialize(0, 4);
            break;
        }
        break;
    case 1:
        switch (prov) {
        case 1:
        case 6:
            r = (s16)Ave_TcpInitialize(1, 5);
            break;
        default:
            r = (s16)Ave_TcpInitialize(0, 2);
            break;
        }
        break;
    }
    Initialized_flags[0] = 1;
    Inet_interface_status[0] = 1;
    CpInetTcpDelayCloseReset();
    return r;
}
typedef struct TCPOPEN {
    s32 addr;                   /* 0x00 */
    u16 port;                   /* 0x04 */
    u16 lport;                  /* 0x06 */
} TCPOPEN;

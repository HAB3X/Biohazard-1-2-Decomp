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

int Ave_PppInit();
int Ave_TcpStat();

// src: MH1 (mh1-xbox cpinet03.c)
s16 CpInetPppInitialize(void) {
    s16 r = Ave_PppInit();

    Initialized_flags[1] = 1;
    return r;
}

// src: MH1 (mh1-xbox cpinet09.c)
int CpInetTcpGetOption(int sock, int buf) {
    int r;

    r = common_error((s16)Ave_GetOpt(sock, 0x2008, 4, buf));
    if (r >= 0) {
    } else {
        return r;
    }
    return common_error((s16)Ave_GetOpt(sock, 0x2001, 4, buf + 4));
}

// src: MH1 (mh1-xbox cpinet09.c)
int CpInetTcpSetOption(int sock, int buf) {
    int r;

    r = common_error((s16)Ave_SetOpt(sock, 0x2008, 4, buf));
    if (r >= 0) {
    } else {
        return r;
    }
    return common_error((s16)Ave_SetOpt(sock, 0x2001, 4, buf + 4));
}

/* Asks the IOP for a socket's state and maps its code (-1, 0..10) to the game's 0..11. */
// src: MH1 (mh1-xbox cpinet16.c)
int CpInetTcpGetStatus(int sock, s16 *st) {
    int r;

    r = common_error((s16)Ave_TcpStat((s16)sock, st, st + 2, st + 3));
    if (r >= 0) {
    } else {
        return r;
    }
    switch (*st) {
    case 0:
        *st = 0;
        break;
    case 1:
        *st = 1;
        break;
    case 2:
        *st = 2;
        break;
    case 3:
        *st = 3;
        break;
    case 4:
        *st = 4;
        break;
    case 5:
        *st = 5;
        break;
    case 6:
        *st = 6;
        break;
    default:
        *st = 7;
        break;
    case 8:
        *st = 8;
        break;
    case 9:
        *st = 9;
        break;
    case 10:
        *st = 10;
        break;
    case -1:
        *st = 11;
        break;
    }
    return r;
}

/* Reads the IOP's PPP status and maps its phase (0..9) and detail (0..13) codes to the game's numbering. The struct
   layouts are MH1's guesses from use. */
// src: MH1 (mh1-xbox cpinet26.c)
typedef struct PPPSTX { s32 v0; s32 v1; s16 v2; s16 h2A; s32 v3; s16 h30; s16 h32; s32 rest[5]; } PPPSTX;
typedef struct PPPOUT { s32 x00; s32 x04; s32 x08; s16 x0C; s16 x0E; s16 x10; } PPPOUT;
int Ave_PppStatus();
int CpInetPppGetStatus(PPPOUT *o) {
    PPPSTX st;
    int r;

    r = (s16)Ave_PppStatus(&st);
    if (r >= 0) {
    } else {
        return r;
    }
    o->x04 = st.v0;
    o->x00 = st.v1;
    switch (st.v2) {
    case 0:
        o->x0C = 0;
        break;
    case 1:
        o->x0C = 1;
        break;
    case 2:
        o->x0C = 2;
        break;
    case 3:
        o->x0C = 3;
        break;
    case 4:
        o->x0C = 4;
        break;
    case 5:
        o->x0C = 5;
        break;
    case 6:
        o->x0C = 6;
        break;
    case 7:
        o->x0C = 7;
        break;
    default:
        o->x0C = 8;
        break;
    case 9:
        o->x0C = 9;
        break;
    }
    o->x08 = st.v3;
    o->x0E = st.h30;
    switch (st.h32) {
    case 0:
        o->x10 = 0;
        break;
    case 1:
        o->x10 = 1;
        break;
    case 2:
        o->x10 = 2;
        break;
    case 3:
        o->x10 = 3;
        break;
    case 4:
        o->x10 = 4;
        break;
    case 5:
        o->x10 = 5;
        break;
    case 6:
        o->x10 = 6;
        break;
    case 7:
        o->x10 = 7;
        break;
    case 8:
        o->x10 = 8;
        break;
    case 9:
        o->x10 = 9;
        break;
    case 10:
        o->x10 = 10;
        break;
    default:
        o->x10 = 11;
        break;
    case 12:
        o->x10 = 12;
        break;
    case 13:
        o->x10 = 13;
        break;
    }
    return r;
}

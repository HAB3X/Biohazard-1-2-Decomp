// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > cpinet_tcp_and_ppp.c */
/* CpInet (Capcom's network layer, over the AVE module on the IOP): starting the network stack (TCP, the system that
   carries the game's connections) for the kind of adapter, the dial-up link (PPP), a connection's two options, and the
   states of a connection and of the dial-up link. From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c)
   2026 itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet08.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"
#include "online_connection_decls.h"
#include "cpinet_tcp_and_ppp_decls.h"



#ifdef VERSION_F1_US
/* CpInetTcpInitialize: network layer, TCP initialize.
   The US and PAL builds' wrapper takes no interface pair, so the device type and driver are not read.
   Games: File 1 only.
   Versions: The USA releases only. */
int CpInetTcpInitialize(int devType, int driver) {
    s16 r = Ave_TcpInitialize();

    Initialized_flags[NET_STARTED_IF] = 1;
    Inet_interface_status[0] = NET_IF_UP;
    return r;
}
#else









/* Brings the network up for the adapter in use (the box that links the console to a phone line or a network cable).
   Its kind (a modem or another dial-up device, or a cable adapter) and its driver (the program that runs that model)
   pick the pair of numbers passed to Ave_TcpInitialize. Answers the AVE result; a type other
   than these three would answer an unset value (the original's own gap; not checked whether any caller can pass one).
   Runs when the game connects to the network.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's USA releases. */
// src: MH1 0x002354C0
int CpInetTcpInitialize(int devType, int driver) {
    int r;

    /* Dial-up: the pair (0, 1) for one modem model (CXT), else (0, 4). Cable: (1, 5) for two adapter models (AN986,
       LAN egg), else (0, 2). */
    switch (devType) {
    case NET_DEV_PPP_OTHER:
    case NET_DEV_MODEM:
        switch (driver) {
        case NET_MODEM_CXTMDM_B:
            r = (s16)Ave_TcpInitialize(0, 1);
            break;
        default:
            r = (s16)Ave_TcpInitialize(0, 4);
            break;
        }
        break;
    case NET_DEV_ETHERNET:
        switch (driver) {
        case NET_DRV_AN986:
        case NET_DRV_LANEGG:
            r = (s16)Ave_TcpInitialize(1, 5);
            break;
        default:
            r = (s16)Ave_TcpInitialize(0, 2);
            break;
        }
        break;
    }
    /* Note the network is up, and reset the delayed closes. */
    Initialized_flags[NET_STARTED_IF] = 1;
    Inet_interface_status[0] = NET_IF_UP;
    CpInetTcpDelayCloseReset();
    return r;
}
#endif

/* CpInetPppInitialize: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Starts the dial-up (PPP) module and notes that it is started. Answers the AVE result. Runs when the game connects by
   modem.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235BF0
s16 CpInetPppInitialize(void) {
    s16 r = Ave_PppInit();

    Initialized_flags[NET_STARTED_PPP] = 1;
    return r;
}

/* CpInetTcpGetOption: CpInet stands for network layer.
   Reads two settings of connection sock (AVE setting numbers 0x2008 and 0x2001, 4 bytes each; what they do is not
   known yet) into buf; answers the first error, else the second read's result. connection_setup.c uses it when it
   sets up the connection to the lobby server.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235600
int CpInetTcpGetOption(int sock, s32 *buf) {
    int r;

    r = common_error((s16)Ave_GetOpt(sock, 0x2008, 4, buf));
    /* An error stops it. Code note: written with an empty branch, the way the original's machine code reads. */
    if (r >= 0) {
    } else {
        return r;
    }
    return common_error((s16)Ave_GetOpt(sock, 0x2001, 4, buf + 1));
}

/* CpInetTcpSetOption: CpInet stands for network layer.
   Sets the same two settings of connection sock (0x2008 and 0x2001; what they do is not known yet) from buf; answers
   the first error, else the second write's result. The lobby connection sets the first to 1 and the second to 0
   (LobbyToMcsInitSocket).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235690
int CpInetTcpSetOption(int sock, s32 *buf) {
    int r;

    r = common_error((s16)Ave_SetOpt(sock, 0x2008, 4, buf));
    if (r >= 0) {
    } else {
        return r;
    }
    return common_error((s16)Ave_SetOpt(sock, 0x2001, 4, buf + 1));
}

/* CpInetTcpGetStatus: CpInet stands for network layer.
   Asks the IOP (the console's second processor, which runs the network program) for connection sock's state, with the
   room left to send and the bytes waiting to be read (the third and fourth numbers of st). Each
   state code stays the same, except -1, which becomes 11, and any code not listed (7, and above 10), which becomes 7.
   Answers the call's result, below 0 on an error. CpInetTcpSelect2 asks it every frame of an online game.
   Name: from Monster Hunter 1's symbols.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235720
int CpInetTcpGetStatus(int sock, s16 *st) {
    int r;

    r = common_error((s16)Ave_TcpStat((s16)sock, (u16 *)st, (u16 *)(st + 2), (u16 *)(st + 3)));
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

/* CpInetPppGetStatus: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Reads the dial-up link's state into o: its addresses, its phase (0 to 9; any other code becomes 8), its speed and its
   error (0 to 13; any other code becomes 11), plus two values whose use is not known yet (unk0, unk10). The phase is
   how far the link has got: 0 down, 4 up. Answers the call's result, below 0 on an error. Runs while the game dials
   in and while it is connected by modem.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236160
s32 CpInetPppGetStatus(NetConnInfo *o) {
    AveInfo st;
    int r;

    r = (s16)Ave_PppStatus(&st);
    if (r >= 0) {
    } else {
        return r;
    }
    o->unk4 = st.unk0;
    o->localAddr = st.localAddr;
    switch (st.phase) {
    case 0:
        o->phase = 0;
        break;
    case 1:
        o->phase = 1;
        break;
    case 2:
        o->phase = 2;
        break;
    case 3:
        o->phase = 3;
        break;
    case 4:
        o->phase = 4;
        break;
    case 5:
        o->phase = 5;
        break;
    case 6:
        o->phase = 6;
        break;
    case 7:
        o->phase = 7;
        break;
    default:
        o->phase = 8;
        break;
    case 9:
        o->phase = 9;
        break;
    }
    o->speed = st.speed;
    o->unkE = st.unk10;
    switch (st.error) {
    case 0:
        o->error = 0;
        break;
    case 1:
        o->error = 1;
        break;
    case 2:
        o->error = 2;
        break;
    case 3:
        o->error = 3;
        break;
    case 4:
        o->error = 4;
        break;
    case 5:
        o->error = 5;
        break;
    case 6:
        o->error = 6;
        break;
    case 7:
        o->error = 7;
        break;
    case 8:
        o->error = 8;
        break;
    case 9:
        o->error = 9;
        break;
    case 10:
        o->error = 10;
        break;
    default:
        o->error = 11;
        break;
    case 12:
        o->error = 12;
        break;
    case 13:
        o->error = 13;
        break;
    }
    return r;
}

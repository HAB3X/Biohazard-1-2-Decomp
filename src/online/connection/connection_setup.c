/* BOTH GAMES | online > connection > connection_setup.c */
/* Setting up the network connection: clearing the connection's work, handing the lobby's connection (its socket: the
   game's end of a TCP link to the server) on to the online game session (MCS), and starting the name lookup (DNS: the
   service that turns a server's name into the number needed to reach it). A modem link is PPP (dial-up); a network
   cable link gets its settings by hand, by DHCP (the network gives them) or by PPP over the cable.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/boot/boot02.c.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"
#include "online_connection_decls.h"
#include "cri/stdlib_2.h"
#include "shared_decls.h"
#include "connection_setup_decls.h"

void *memset(void *, int, int);

/* Clears the connection's state (the first 16 of InetSys's 18 bytes, the game's session numbers kept in InetGame, the
   4,096-byte buffer, the modem status and ConnWork) and marks the socket (the number of the open internet connection)
   as not set (-1). Runs when the game starts going online
   (CnInetNetworkAveTcpPoll, CnfWork_Connect).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022FE70
void InetConnectInitialize(void) {
    memset(&InetSys, 0, 16);   /* the first 16 of its 18 bytes */
    memset(InetGame, 0, 20);
    memset(InetBuf, 0, 4096);
    memset(&PppStatusv, 0, sizeof(PppStatusv));
    memset(ConnWork, 0, 44);
    gConnSocket[0] = -1;
}

/* Keeps sock, the connection to the lobby server, for the online game session and sets two of its connection
   settings through CpInetTcpGetOption and CpInetTcpSetOption, which hold the setting numbers (0x2008 is set to 1 and
   0x2001 to 0; what the two do is not known yet). Runs when the lobby starts its messages
   (LobbyConnect_StepStartMessages).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022FF00
void LobbyToMcsInitSocket(s32 sock) {
    s32 opt[2];

    gConnSocket[0] = sock;
    CpInetTcpGetOption(gConnSocket[0], opt);
    opt[0] = 1;
    opt[1] = 0;
    CpInetTcpSetOption(gConnSocket[0], opt);
}

/* What the game keeps after InetGame's first two bytes (the number of players, our player number): two bytes and
   seven halfwords, all cleared here, then the line speed in hundreds of bits a second. */
#ifdef VERSION_F2
#define GAME_COUNTS D_0032CE82
#else
#define GAME_COUNTS (InetGame + 2)
#endif

/* Gets the online game session ready after the lobby: keeps the number of players (num) and this console's player
   number (me), the line speed (from the modem when it is one, else 99,900 bits a second; kept in hundreds of bits a
   second), and clears the
   session's counts. Runs while the lobby connects (LobbyConnect_StepOpenSocket, LobbyConnect_StepStartMessages).
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   How the games differ: File 2 keeps the counts in a block of its own (D_0032CE82), File 1 right after the two numbers
   in InetGame. File 1
   also reads a number from name's sixth letter on (atoi) and does nothing with it.

   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x0022FF50
void LobbyToMcsInit(s8 num, s8 me, char *name) {
    /* The line speed: 99,900 bits a second, unless the modem says otherwise. */
    PppStatusv.speed = 99900;
    switch (CurDevice->type) {
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        CpInetPppGetStatus(&PppStatusv);
        break;
    default:
        break;
    }
    /* The number of players and ours, then the cleared counts and the speed in hundreds. */
    InetGame[0] = num;
    InetGame[1] = me;
    GAME_COUNTS[0] = 0;
    GAME_COUNTS[1] = 0;
    *(s16 *)(GAME_COUNTS + 2) = 0;
    *(s16 *)(GAME_COUNTS + 4) = 0;
    *(s16 *)(GAME_COUNTS + 6) = 0;
    *(s16 *)(GAME_COUNTS + 8) = 0;
    *(s16 *)(GAME_COUNTS + 10) = 0;
    *(s16 *)(GAME_COUNTS + 12) = 0;
    *(s16 *)(GAME_COUNTS + 14) = 0;
    *(s16 *)(GAME_COUNTS + 16) = PppStatusv.speed / 100;
#ifndef VERSION_F2
    atoi(name + 5);
#endif
}

/* Starts the name look-up with two name servers (the machines that turn a server's name into its address): the ones
   the player set by hand (MyDns1, MyDns2), or else the ones the modem link (PPP) or the cable's DHCP gave (out[2] and
   out[3] of their status). Then empties both stores of names already looked up. Does nothing without
   a network device. Runs while the connection starts (prot_00 in net_connection.c, and the steps of DNAS, Sony's online
   disc check).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00237DC0
void InetDnsSetAll(void) {
    s32 out[6];
    s32 gotFirst;
    s32 gotSecond;
    s32 first;
    s32 second;

    gotFirst = 0;
    gotSecond = 0;
    if (CurDevice != 0) {
        /* A name server not set by hand: ask the link for its own. */
        if (MyDns1 == 0 || MyDns2 == 0) {
            switch (CurDevice->type) {
            case NET_DEV_MODEM:
                CpInetPppGetDns(out);
                gotFirst = out[2];
                gotSecond = out[3];
                break;
            case NET_DEV_ETHERNET:
                switch (MyEtherInitMode) {
                case 2:
                    CpInetPppGetDns(out);
                    gotFirst = out[2];
                    gotSecond = out[3];
                    break;
                case 0:
                    break;
                case 1:
                    CpInetDhcpGetDns(MyDomain, gNetDhcpBuf);
                    gotFirst = gNetDhcpBuf[0];
                    gotSecond = gNetDhcpBuf[1];
                    break;
                }
                break;
            }
        }
        /* A server set by hand wins over the link's. */
        first = MyDns1 != 0 ? MyDns1 : gotFirst;
        second = MyDns2 != 0 ? MyDns2 : gotSecond;
        CpInetDnsInitialize(MyDomain, first, second);
        InetDnsCacheInitialize();
        CpInetHttpResolvCacheInitialize();
    }
}

/* Always answers 1. A leftover: in Monster Hunter it has the same 8-byte body, and its two callers wait here for 2, 3
   or 4, but the online library always starts past that step (CnInetNetworkInitialize_online jumps to step 2 and
   CngSessionStart_online to state 3), so neither wait is ever reached.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00230060 (same size)
s32 InetConnectStart(void) {
    return 1;
}

/* BOTH GAMES | online > connection > connect_disconnect_step.c */
/* Taking the console off the network: the disconnect step of the connection code, and the long step machine that shuts
   each layer of the connection down in turn (the lobby's link, the name lookup, the route, the network address, the
   dial-up or Ethernet layer, then TCP itself). It runs when the player leaves the online game or the connection is
   lost.

   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox contributors;
   LICENSES/borrowed-mh1.txt): src/main/net/netdev16.c.

   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "capcom/net_tcp.h"
#include "connect_disconnect_step_decls.h"

/* Connection handler 2, the disconnect: one step a call. Step 0 starts it; step 1 runs InetDisconnectAll until all is
   down, then clears the caller's counters, goes back to handler 0 and answers NET_STEP_STOPPED (4). Answers 0 while it
   is busy. The connection code (_device_check, from the handler table) runs it each frame while disconnecting. Each
   call also moves the progress bar one place on (InetSys.progress).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002399A0
int prot_02(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err) {
    /* Move the progress bar on by one, to at most its end. */
    InetSys.progress[1] = (InetSys.progress[1] < InetSys.progress[0]) ? InetSys.progress[1] + 1 : InetSys.progress[0];
    switch (*step) {
    case 0:
        /* Step 0: start the disconnect. */
        *step = *step + 1;
        *discStep = 0;
        *timer = 0;
        return 0;
    case 1:
        /* Step 1: shut down a step a call; when all is down, reset and stop. */
        if (InetDisconnectAll(discStep, timer) != 0) {
            *handler = 0;
            *step = 0;
            *discStep = 0;
            *timer = 0;
            *cancelHold = 0;
            *retries = 0;
            *retries2 = 0;
            return NET_STEP_STOPPED;
        }
        return 0;
    default:
        return 0;
    }
}

/* Takes the network down, one step a call (step and timer belong to the caller). Answers 1 when everything is down, 0
   before. Runs each frame while the game leaves the network (the online game's end, a lost connection, the network
   check).

   Words used here: TCP is the set of rules that carries the game's data over a connection; the route is the console's
   note of where to send data bound for the internet; a layer is one part of the network program (the dial-up part,
   the cable part, the TCP part).

   Step map (*step): 0 check the link; 1 close the lobby's socket (the game's end of a network link); 2 wait,
   then go on; 3 drop the name lookup (DNS) and take the route and the link down; 4 and 5 give back the address DHCP
   lent (at most 300 frames, 10 seconds); 6 stop the dial-up (PPP) or cable (Ethernet) part; 7 wait for PPP to end,
   checking once a second (30 frames); 8 clean that part up; 9 stop TCP; 10 and 20 wait, then done.

   How the connection differs: type 1 is a LAN adaptor (Ethernet cable), set up with fixed addresses (mode 0), by DHCP
   (1) or by PPPoE (2: the dial-up rules run over the cable); types 2 and 3 are a modem or another PPP device.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
int InetDisconnectAll(s8 *step, s16 *timer) {
    s32 ret;

    InetDbgPrint(1, 0x1A, 1, D_00234E40 /* "TCP&PPP DISCONNECTING...\n" */);
    switch (*step) {
    case 0:
        /* Step 0: no link: straight to the end; link up (3): close the socket first; else go to the wait. */
        if (CpInetInterfaceGetStatus() == 0) {
            *step = 20;
            *timer = 0;
        } else if (CpInetInterfaceGetStatus() == 3) {
            *step = *step + 1;
            *timer = 0;
            return 0;
        } else {
            *step = 2;
            *timer = 0;
        }
        return 0;
    case 1:
        /* Step 1: close the lobby's socket and forget its connection. */
        CpInetTcpClose(gConnSocket);
        memset(ConnWork, 0, sizeof(ConnWork));
        gConnSocket[0] = -1;
        *step = *step + 1;
        *timer = 0;
        return 0;
    case 2:
        /* Step 2: wait out the timer; a link still connecting (state 2) skips to step 6, which stops it. */
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        if (CpInetInterfaceGetStatus() == 2) {
            *step = 6;
        } else {
            *step = *step + 1;
        }
        return 0;
    case 3:
        /* Step 3: drop the name lookup, then take the route and the link down for this kind of connection. */
        CpInetDnsDispose();
        if (CurDevice->type == 1) {
            switch (MyEtherInitMode) {
            case 0:
                CpInetRouteDel(0, MyGateway);
                CpInetNdgIfDown(0);
                *step = 6;
                break;
            case 1:
                CpInetRouteDel(0, MyGateway);
                CpInetNdgIfDown(0);
                *step = *step + 1;
                break;
            case 2:
                CpInetPppIfDown(0);
                *step = 6;
                break;
            }
        } else {
            CpInetPppIfDown(0);
            *step = 6;
        }
        return 0;
    case 4:
        /* Step 4: give the DHCP address back; on to step 6 when that is done at once, else wait in step 5. */
        gNetDhcpBuf[0] = MyIPAddr;
        gNetDhcpBuf[1] = 0;
        if (CpInetDhcpReleaseNb(gNetDhcpBuf, 5) != 0) {
            CpInetDhcpDispose();
            *step = *step + 2;
        } else {
            *step = *step + 1;
            *timer = 300;
        }
        return 0;
    case 5:
        /* Step 5: wait for DHCP to finish (or the 300 frames to run out). */
        switch (CpInetDhcpTimer()) {
        default:
            if (0 < (*timer)--) {
                break;
            }
            *timer = 0;
            /* fall through */
        case 0:
        case -2:
        case -1:
            CpInetDhcpDispose();
            *step = *step + 1;
            *timer = 0;
            break;
        }
        return 0;
    case 6:
        /* Step 6: stop PPP (wait up to 300 frames in step 7) or the Ethernet layer (30 frames, skip to step 8). */
        switch (CurDevice->type) {
        case 2:
        case 3:
            CpInetPppFinish(0);
            *timer = 300;
            *step = *step + 1;
            break;
        case 1:
            switch (MyEtherInitMode) {
            case 2:
                CpInetPppFinish(0);
                *timer = 300;
                *step = *step + 1;
                break;
            case 1:
            case 0:
                CpInetNdgFinish();
                *timer = 30;
                *step = *step + 2;
                break;
            }
            break;
        }
        return 0;
    case 7:
        /* Step 7: wait for PPP to end, checking its state once a second. */
        (*timer)--;
        if (*timer <= -1) {
            *step = *step + 1;
            *timer = 0;
        } else if (*timer % 30 == 0) {
            ret = CpInetPppGetStatus(&PppStatusv);
            if (PppStatusv.phase == 0 || ret < 0) {
                *step = *step + 1;
                *timer = 0;
            }
        }
        return 0;
    case 8:
        /* Step 8: after the wait, clean up the layer that was stopped. */
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        switch (CurDevice->type) {
        case 2:
        case 3:
            CpInetPppCleanup();
            break;
        case 1:
            switch (MyEtherInitMode) {
            case 2:
                CpInetPppCleanup();
                break;
            case 1:
            case 0:
                CpInetNdgCleanup();
                break;
            }
            break;
        }
        *step = *step + 1;
        *timer = 20;
        return 0;
    case 9:
        /* Step 9: after 20 frames, stop TCP. */
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        CpInetTcpTerminate();
        *step = *step + 1;
        *timer = 20;
        return 0;
    case 10:
        /* Step 10: after 20 more frames, on to the last wait. */
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        *step = 20;
        *timer = 0;
        return 0;
    case 20:
        /* Step 20: after the timer, done: answer 1. */
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        *step = 0;
        *timer = 0;
        return 1;
    }
    return 0;
}

/* BOTH GAMES | online > connection > net_connection.c */
/* Connecting the PlayStation 2 to the internet, one step a frame, while the "connecting" window and its progress bar
   show. Two kinds of connection: dial-up (PPP, the way a modem or a PPPoE broadband line logs in to the provider;
   prot_00) and Ethernet with a fixed address or one the network gives (DHCP; prot_01). Also the cache of names looked
   up (DNS: turning a name such as a server's into its number address) and the device check. Each prot_ step function is
   called with the connection's state (handler, step, timers, retry counts, error) kept by its caller; on a failure it
   puts the error in *err and hands over to the disconnect handler (prot_02).

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_connection.c.

   Games: Both games.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/yn.h"                /* NetDevice */
#include "capcom/net_tcp.h"
#include "capcom/arena.h"
#include "capcom/net_connection.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "net_connection_decls.h"


typedef s32 (*NetMsgFn)(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2,
                        s8 *err);

int strncmp(const char *a, const char *b, u32 n);
extern NetMsgFn gNetMsgHandlers[];

/* Empties the game's short memory of server names it has already turned into number addresses (the last eight that
   InetDnsGetIPAddress looked up), so they are asked for afresh. Runs when the connection sets its name servers
   (InetDnsSetAll), each time you go online. Returns 0.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0030B0C0
// src: MH1 0x00237B70
s32 InetDnsCacheInitialize(void) {
    memset(gNetHostCache, 0, 2080U);
    gNetHostCacheNext = 0;
    return 0;
}

/* Turns a server's name (such as the lobby server's) into its number address, the form the internet sends data to. The
   lobby calls it each frame while it connects to the lobby server (LobbyServer_Connect). A name already written as
   numbers ("192.168.0.1"), or one of the last eight looked up, is answered at once; any other name is asked of a name
   server (DNS, the internet's directory of names), and later calls wait for the answer. *state is the caller's step (0
   ask, 1 wait for the answer); *timer is only ever set back to 0 here. Returns 1 with *addr set, 0 while waiting, -1
   when the name cannot be found.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00237BA0
s32 InetDnsGetIPAddress(s8 *state, s16 *timer, u32 *addr, char *name) {
    s32 ip;
    s32 i;
    HostEntry *e;
    s32 r;

    switch (*state) {
    case 0:
        *addr = parse_ipv4_string(name);
        if (*addr != 0) {
            *state = 0;
            *timer = 0;
            return 1;
        }
        for (i = 0; i < 8; i++) {
            e = &gNetHostCache[i];
            if (strncmp((char *)e->name, name, 0x100) == 0) {
                *state = 0;
                *timer = 0;
                *addr = e->addr;
                return 1;
            }
        }
        gNetDnsReq = CpInetDnsGetTicket(name);
        if (gNetDnsReq == -1) {
            return -1;
        }
        (*state)++;
        *timer = 0;
        break;
    case 1:
        r = CpInetDnsLookUp(gNetDnsReq, &ip);
        switch (r) {
        case -3:
            return 0;
        default:
        case -2:
        case -1:
            CpInetDnsReleaseTicket(gNetDnsReq);
            *state = 0;
            *timer = 0;
            return -1;
        case 1:
            CpInetDnsReleaseTicket(gNetDnsReq);
            *state = 0;
            *timer = 0;
            *addr = ip;
            e = &gNetHostCache[gNetHostCacheNext];
            strncpy((char *)e->name, name, 0x100);
            e->addr = ip;
            gNetHostCacheNext++;
            gNetHostCacheNext = gNetHostCacheNext % 8;
            return 1;
        }
    }
    return 0;
}

/* Checks the network adapter at the start of each frame of connecting (prot_00 and prot_01). When an Ethernet adapter
   has been swapped (the line is down and AVE, the network program that drives it, takes the new one), it notes the new
   adapter's number in the device's record. Returns 0 when all is well (always 0 for a modem), -1 when the new adapter
   cannot be read or taken (its record then says -1) or the check fails; the player then sees the "no device" error and
   the connection stops.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0030B530
// src: MH1 0x00237F40
s32 _device_check(void) {
    s32 change[1];
    s32 deviceId[1];
    s32 res;

    if (CurDevice->type != NET_DEV_ETHERNET) {
        return 0;
    }
    res = CpInetDevChanged((s32 *)change);
    switch (res) {
    case 0:
        return 0;
    case 1:
        if ((CpInetDevGetStatus(0, (s32 *)deviceId) > 0) && (CpInetInterfaceGetStatus() == 0) &&
        (CpInetDevSelect(deviceId[0]) == 0)) {
            CurDevice->status = deviceId[0];
            return 0;
        }
        CurDevice->status = -1;
    default:
        return -1;
    }
}

/* Does one frame of connecting: runs whichever of the three connection jobs is current (*handler: 0 dial-up, prot_00; 1
   Ethernet, prot_01; 2 hang up, prot_02) and hands it the connection's notes: its step, the hang-up step, its frame
   timer, how long cancel has been held, its two counts of tries left and the error. InetConnectAll calls it every frame
   while the "connecting" window shows. The debug print here is empty in the released game. Returns the job's answer: 0
   still busy, else how it ended (2 connected, 4 stopped, 5 dial again).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x0030B720
// src: MH1 0x00238110
s32 InetConnectAllCore(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2,
                    s8 *err) {
    InetDbgPrint(1, 27, 1, lit_365_0036CF10, *timer, *handler, *step, *discStep, *err);
    return gNetMsgHandlers[*handler](handler, step, discStep, timer, cancelHold, retries, retries2, err);
}

#define NET_RESET(e)                                                                                                   \
    *err = (e);                                                                                                        \
    *handler = NET_HANDLER_DISCONNECT;                                                                                 \
    *step = 0;                                                                                                         \
    *discStep = 0;                                                                                                     \
    *timer = 0;                                                                                                        \
    *cancelHold = 0;                                                                                                   \
    *retries = 0;                                                                                                      \
    *retries2 = 0

/* One frame of a dial-up connection, while the "connecting" window and its bar show. Dial-up uses PPP, the way a modem
   (or PPPoE, the same log-in over a broadband line) logs in to the internet provider with a user name and password. It
   sets the dial settings, starts the network code and PPP, dials, and follows PPP until it is up, moving the bar. Some
   PPP errors dial again: 1 (try again: 3 tries), 2 (dial again with the other dial type, a setting of how the number is
   dialled), 5 (dial again with the next line mode, how the modem talks to the line) and 12 (line busy: 2 tries). Any
   other failure, or the player holding cancel past a count of 30 (NET_CANCEL_AT), ends with an error. Returns 0 while
   busy, else 2 connected, 4 stopped (no device) or 5 dial again.
   Steps: 0 start; 10 the dial settings; 1 the network code; 2 PPP; 3 dial (it goes straight to 5: step 4 is never
   reached); 5 watch PPP; 6 up; 7 the bar full; 99 and 100 hang up before dialling again. Each step does its work and
   stops for this frame; the next step runs next frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 Net_ConnectPppStep (mh2-decomp net_connection.c, CC0): the same steps
s32 prot_00(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err) {
    char *chat[2];
    s32 opt;

    if (_device_check() < 0) {
        NET_RESET(NET_ERR_NO_DEVICE);
        return 0;
    }
    InetSys.progress[1] = (InetSys.progress[1] < InetSys.progress[0]) ? InetSys.progress[1] + 1 : InetSys.progress[0];
    switch (*step) {
    case 0:
        /* Step 0: no device: stop. Else clear the bar and the counts (3 tries for error 1, 2 for "line busy").
           Next frame: step 10. An Ethernet adapter with a fixed address or one the network gives (DHCP) is not
           dial-up: it goes to the Ethernet job (prot_01) instead. */
        if (CurDevice == NULL) {
            *err = NET_ERR_NO_DEVICE;
            return NET_STEP_STOPPED;
        }
        InetSys.unkE = 10;
        InetSys.progress[0] = 0;
        InetSys.progress[1] = 0;
        *discStep = 0;
        *timer = 0;
        *cancelHold = 0;
        *retries = 3;
        *retries2 = 2;
        if (CurDevice->type == NET_DEV_ETHERNET) {
            switch (MyEtherInitMode) {
            case NET_LAN_PPPOE:
                *step = 10;
                break;
            case NET_LAN_DHCP:
            case NET_LAN_STATIC:
                *handler = NET_HANDLER_LAN;
                break;
            }
        } else {
            *step = 10;
        }
        return 0;
    case 10:
        /* Step 10: the dial settings: the modem's script, the number, the user name and password. */
        CpInetPppGetATScript(CurDevice->type, CurDevice->driver, 0, 2, chat);
        *step = 1;
        Ppp_start_param.cfg = &Ppp_open_param;
        Ppp_open_param.modem = &Ppp_serial_param;
        Ppp_open_param.auth = &Ppp_dial_param;
        Ppp_open_param.lineMode = Ppp_connection_param;
        Ppp_open_param.confText = MyDialNumber;
        Ppp_open_param.authName = MyUserName;
        Ppp_open_param.authKey = MyPassword;
        Ppp_serial_param.opt[0] = 4;
        Ppp_start_param.unk4 = 0;
        Ppp_serial_param.opt[1] = 0;
        Ppp_serial_param.opt[2] = 0;
        Ppp_serial_param.opt[3] = 1;
        Ppp_serial_param.opt[4] = 1;
        Ppp_start_param.isPppoe = MyEtherInitMode == NET_LAN_PPPOE;
        Ppp_start_param.phyMode = NdgNegoMode;
        Ppp_open_param.chat0 = chat[0];
        Ppp_open_param.chat1 = chat[1];
        Ppp_dial_param.flag = MyDialType;
        if (MyDialOutline[0] == 0) {
            Ppp_dial_param.authKind = 0;
            Ppp_dial_param.authText = D_00234E08;
        } else {
            Ppp_dial_param.authKind = 1;
            Ppp_dial_param.authText = MyDialOutline;
        }
        memset(Ppp_connection_param, 0, 16);
        Ppp_connection_param[0] = PppRecognize;
        return 0;
    case 1:
        /* Step 1: after the wait, start the network code (TCP, the internet's way of sending data). */
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        InetSys.progress[0] = 2;
        if (CpInetTcpInitialize(CurDevice->type, CurDevice->driver) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        return 0;
    case 2:
        /* Step 2: start PPP. */
        InetSys.progress[0] = 4;
        if (CpInetPppInitialize() < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        opt = 10;
        CpInetPppSetOption(&opt);
        (*step)++;
        *timer = 0;
        return 0;
    case 3:
        /* Step 3: find the modem and dial. Then wait 59 frames (about 2 seconds) and go straight to step 5. */
        InetSys.progress[0] = 6;
        if (CurDevice->type == NET_DEV_MODEM || CurDevice->type == NET_DEV_PPP_OTHER) {
            CurDevice->status = CpInetPppGetUsbDeviceID();
            if (CurDevice->status < 0) {
                NET_RESET(NET_ERR_NO_DEVICE);
                return 0;
            }
        }
        if (CpInetPppStart(&Ppp_start_param) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        memset(&PppStatusv, 0, 20);
        *step += 2;
        *timer = 59;
        return 0;
    case 4:
        /* Step 4: never reached (step 3 skips it); it would wait 29 frames (1 second) before step 5. */
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        (*step)++;
        *timer = 29;
        return 0;
    case 5:
        /* Step 5: watch PPP until it is up, asking once a second (every 30 frames) and moving the bar on. PPP's phase
           sets how far the bar may creep (InetSys.unkE, out of 100): phase 1 up to 12, 2 up to 60, 3 up to 70, and
           4, up, to 80 (on to step 6).
           Phases 0 (down) and 5 to 9 are failures: the error says whether to dial again. */
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        if (CpInetPppGetStatus(&PppStatusv) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        switch (PppStatusv.phase) {
        case 1:
            InetSys.unkE = 12;
            if (InetSys.progress[0] < 11) {
                InetSys.progress[0] = 11;
            }
            break;
        case 2:
            InetSys.unkE = 60;
            if (InetSys.progress[0] < 12) {
                InetSys.progress[0] = 12;
            }
            break;
        case 3:
            InetSys.unkE = 70;
            if (InetSys.progress[0] < 60) {
                InetSys.progress[0] = 60;
            }
            break;
        case NET_PPP_PHASE_UP:
            InetSys.unkE = 80;
            if (InetSys.progress[0] < 70) {
                InetSys.progress[0] = 70;
            }
            (*step)++;
            break;
        case NET_PPP_PHASE_DOWN:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            switch (PppStatusv.error) {
            case NET_PPP_ERR_FLAG:
                if (_reset_dialtype() == 0) {
                    *step = 99;
                } else {
                    NET_RESET(NET_ERR_PPP_FLAG);
                }
                break;
            case NET_PPP_ERR_BUSY:
                if (--(*retries2) == 0) {
                    NET_RESET(NET_ERR_PPP_LINE);
                } else {
                    *step = 99;
                }
                break;
            case NET_PPP_ERR_RETRY:
                if (--(*retries) == 0) {
                    NET_RESET(NET_ERR_FAILED);
                } else {
                    *step = 99;
                }
                break;
            case NET_PPP_ERR_LINEMODE:
                if (_reset_recognize() == 0) {
                    *step = 99;
                } else {
                    NET_RESET(NET_ERR_FAILED);
                }
                break;
            case 3:
                NET_RESET(NET_ERR_PPP_E3);
                break;
            case 6:
                NET_RESET(NET_ERR_PPP_E6);
                break;
            case 13:
                NET_RESET(NET_ERR_PPP_LINE);
                break;
            default:
                NET_RESET(NET_ERR_FAILED);
                break;
            }
            return 0;
        default:
            NET_RESET(NET_ERR_FAILED);
            break;
        }
        *timer = 29;
        return 0;
    case 6:
        /* Step 6: up: fill the bar, keep the dial type that worked for next time, set the name servers and note this
           console's address. */
        InetSys.unkE = 100;
        InetSys.progress[0] = 100;
        (*step)++;
        _decide_dialtype();
        InetDnsSetAll();
        CpInetPppIfUp(0);
        MyIPAddr = PppStatusv.localAddr;
        return 0;
    case 7:
        /* Step 7: when the bar has caught up to full, connected. Reset the notes so the next connection starts at
           step 0 of this job. */
        if (InetSys.progress[1] == 100) {
            *handler = NET_HANDLER_PPP;
            *step = 0;
            *timer = 0;
            *cancelHold = 0;
            *retries = 0;
            *retries2 = 0;
            return NET_STEP_CONNECTED;
        }
        return 0;
    case 99:
        /* Step 99: hang up (step 100, over as many frames as it needs), then wait 90 frames (3 seconds) in step 1 and
           dial again. */
        (*step)++;
        *discStep = 0;
        *timer = 0;
        return 0;
    case 100:
        if (InetDisconnectAll(discStep, timer) != 0) {
            InetSys.progress[0] = 0;
            InetSys.unkE = 10;
            *step = 1;
            *discStep = 0;
            *timer = 90;
            *cancelHold = 0;
            return NET_STEP_REDIAL;
        }
        return 0;
    default:
        return 0;
    }
}

/* One frame of an Ethernet (network cable) connection, while the "connecting" window and its bar show. The console's
   address is either fixed (typed in the settings) or given by the network (DHCP: the router hands out an address). It
   starts the network code and the cable link, sets the address or waits for one, then sets the default route (the
   router, the way out to the internet) and the name servers (which turn server names into number addresses), and checks
   the link. No link for 450 frames (15 seconds), or a failed DHCP, tries again up to 3 times. Any other failure, or the
   player holding cancel past a count of 30 (NET_CANCEL_AT), ends with an error. Returns 0 while busy, 2 connected or 5
   try again.
   Steps: 0 start, 1 wait, 2 the network code, 3 Ethernet (then 10 for a fixed address, 20 for DHCP); 10 to 13 the fixed
   address; 20 to 24 DHCP; 30 the link's status, 31 the bar full; 99 and 100 disconnect before trying again. Each step
   does its work and stops for this frame; the next step runs next frame.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 Net_ConnectLanStep (mh2-decomp net_connection.c, CC0): the same steps
s32 prot_01(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err) {
    s32 dhcpState;

    if (_device_check() < 0) {
        NET_RESET(NET_ERR_NO_DEVICE);
        return 0;
    }
    InetSys.progress[1] = (InetSys.progress[1] < InetSys.progress[0]) ? InetSys.progress[1] + 1 : InetSys.progress[0];
    switch (*step) {
    case 0:
        /* Step 0: clear the counts. Next frame: step 1. */
        (*step)++;
        *discStep = 0;
        *timer = 0;
        *cancelHold = 0;
        *retries = 0;
        *retries2 = 0;
        return 0;
    case 1:
        /* Step 1: after the wait (none the first time, 90 frames, 3 seconds, before a new try), start the bar. */
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        InetSys.unkE = 10;
        InetSys.progress[0] = 0;
        (*step)++;
        return 0;
    case 2:
        /* Step 2: start the network code (TCP). */
        InetSys.progress[0] = 2;
        if (CpInetTcpInitialize(CurDevice->type, CurDevice->driver) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        return 0;
    case 3:
        /* Step 3: start Ethernet; DHCP goes to step 20, a fixed address to step 10. */
        InetSys.progress[0] = 6;
        if (CpInetNdgInitialize() < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        switch (MyEtherInitMode) {
        case NET_LAN_DHCP:
            *step = 20;
            break;
        case NET_LAN_STATIC:
            *step = 10;
            break;
        }
        return 0;
    case 10:
        /* Step 10: the fixed address and mask. */
        InetSys.unkE = 20;
        if (InetSys.progress[0] < 10) {
            InetSys.progress[0] = 10;
        }
        gNetDhcpBuf[0] = MyIPAddr;
        gNetDhcpBuf[1] = MyNetmask;
        if (CpInetNdgSetConfig(gNetDhcpBuf) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        return 0;
    case 11:
        /* Step 11: start the link. */
        if (CpInetNdgStart(NdgNegoMode) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        *timer = 0;
        return 0;
    case 12:
        /* Step 12: wait for the link, moving the bar each second. */
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        (*timer)++;
        if (CpInetNdgPolling() != 0) {
            InetSys.unkE = 70;
            if (InetSys.progress[0] < 20) {
                InetSys.progress[0] = 20;
            }
            (*step)++;
            *timer = 150; /* step 13 waits 150 frames (5 seconds) */
            *retries = 0;
            return 0;
        }
        if (*timer > 450) {
            if (*retries >= 3) {
                NET_RESET(NET_ERR_FAILED);
            } else {
                *step = 99;
                (*retries)++;
            }
        }
        return 0;
    case 13:
        /* Step 13: a 5-second wait, then set the name servers and the route to the router, and on to step 30. */
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        if (0 < (*timer)--) {
            return 0;
        }
        *timer = 0;
        InetSys.unkE = 100;
        if (InetSys.progress[0] < 70) {
            InetSys.progress[0] = 70;
        }
        InetDnsSetAll();
        if (CpInetRouteAdd(0, MyGateway) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        *step = 30;
        return 0;
    case 20:
        /* Step 20: DHCP: start the link. */
        InetSys.unkE = 20;
        if (InetSys.progress[0] < 11) {
            InetSys.progress[0] = 11;
        }
        if (CpInetNdgStart(NdgNegoMode) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        *timer = 0;
        return 0;
    case 21:
        /* Step 21: wait for the link. */
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        (*timer)++;
        if (CpInetNdgPolling() != 0) {
            InetSys.unkE = 60;
            if (InetSys.progress[0] < 20) {
                InetSys.progress[0] = 20;
            }
            (*step)++;
            *timer = 0;
            return 0;
        }
        if (*timer > 450) {
            if (*retries >= 3) {
                NET_RESET(NET_ERR_FAILED);
            } else {
                *step = 99;
                (*retries)++;
            }
        }
        return 0;
    case 22:
        /* Step 22: ask the network for an address (DHCP). */
        if (CpInetDhcpInitialize() < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        if (CpInetDhcpRequestNb(0, 5) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        (*step)++;
        *timer = 0;
        return 0;
    case 23:
        /* Step 23: wait for the answer. */
        if (*cancelHold > NET_CANCEL_AT) {
            CpInetDhcpDispose();
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        (*timer)++;
        dhcpState = CpInetDhcpTimer();
        if (dhcpState < 0) {
            if (*retries >= 3) {
                CpInetDhcpDispose();
                NET_RESET(NET_ERR_DHCP);
            } else {
                CpInetDhcpDispose();
                *step = 99;
                (*retries)++;
            }
            return 0;
        }
        switch (dhcpState) {
        case 3:
            InetSys.unkE = 70;
            if (InetSys.progress[0] < 60) {
                InetSys.progress[0] = 60;
            }
            CpInetDhcpGetIfInfo(gNetDhcpBuf);
            MyIPAddr = gNetDhcpBuf[0];
            MyNetmask = gNetDhcpBuf[1];
            CpInetNdgSetConfig(gNetDhcpBuf);
            (*step)++;
            *timer = 90; /* step 24 waits 90 frames (3 seconds) */
            break;
        }
        return 0;
    case 24:
        /* Step 24: a short wait with the bar moving. */
        if (*timer % 30 == 0) {
            InetSys.progress[0] = (InetSys.progress[0] < InetSys.unkE) ? InetSys.progress[0] + 1 : InetSys.unkE;
        }
        if (0 < --(*timer)) {
            return 0;
        }
        *timer = 0;
        InetSys.unkE = 100;
        if (InetSys.progress[0] < 70) {
            InetSys.progress[0] = 70;
        }
        InetDnsSetAll();
        if (CpInetDhcpGetGateway(gNetDhcpBuf) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        MyGateway = gNetDhcpBuf[0];
        if (CpInetRouteAdd(0, MyGateway) < 0) {
            NET_RESET(NET_ERR_FAILED);
            return 0;
        }
        *step = 30;
        return 0;
    case 30:
        /* Step 30: bring the link up and check it. */
        CpInetNdgIfUp(0);
        D_0023BC10 = 0;
        if (CpInetNdgGetStatus(&D_0023BC10) < 0 || D_0023BC10 == 0) {
            NET_RESET(NET_ERR_IF_OPT8);
            return 0;
        }
        InetSys.unkE = 100;
        InetSys.progress[0] = 100;
        (*step)++;
        *discStep = 0;
        *timer = 0;
        *cancelHold = 0;
        *retries = 0;
        *retries2 = 0;
        return 0;
    case 31:
        /* Step 31: when the bar has caught up to full, connected. The notes go back to handler 0, step 0 (the
           dial-up job's start, which sends an Ethernet connection on to this job), ready for the next connection. */
        if (InetSys.progress[1] == 100) {
            *handler = NET_HANDLER_PPP;
            *step = 0;
            *timer = 0;
            *cancelHold = 0;
            *retries = 0;
            *retries2 = 0;
            return NET_STEP_CONNECTED;
        }
        return 0;
    case 99:
        /* Step 99: disconnect (step 100), then try again. */
        (*step)++;
        *discStep = 0;
        *timer = 0;
        return 0;
    case 100:
        if (InetDisconnectAll(discStep, timer) != 0) {
            InetSys.progress[0] = 0;
            InetSys.unkE = 10;
            *step = 1;
            *discStep = 0;
            *timer = 90;
            *cancelHold = 0;
            return NET_STEP_REDIAL;
        }
        return 0;
    default:
        return 0;
    }
}

/* The three connection jobs, by the number the caller keeps in *handler: dial-up, Ethernet, and hanging up. */
NetMsgFn gNetMsgHandlers[3] = { (NetMsgFn)prot_00, (NetMsgFn)prot_01, (NetMsgFn)prot_02 };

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
extern NetMsgFn gNetMsgHandlers[4];

/* Empties the cache of the last eight host names InetDnsGetIPAddress looked up. Returns 0.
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

/* Resolves name to an address, a step a call: a dotted address or one of the last eight looked up at once, else a
   DNS query. *state and *timer are the caller's; 1 with *addr set, 0 while waiting, -1 on failure.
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

/* Checks the network adapter each frame of connecting. For an Ethernet adapter that has changed (the line is down and
   AVE, Sony's Ethernet driver, takes the new one) it keeps the new adapter's id in its status. Returns 0 when all is
   well (always 0 for other kinds of device), -1 when its record cannot be read, the adapter is not taken (status
   becomes -1) or the check fails.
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

/*
 * Logs (InetDbgPrint, compiled out) and runs the connection handler for *handler
 * (NET_HANDLER_*: prot_00 to prot_02), passing it the connection's step, disconnect step, timer, cancel count, two
 * retry counts and error code. Returns the handler's value (0 busy, NET_STEP_*).
 * Both games.
 */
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

/* One frame of the dial-up (PPP) connection, by a modem or PPPoE on an Ethernet adapter. Sets the dial settings up,
   starts the network code and PPP, dials and follows PPP until it is up, moving the progress bar. PPP errors 1, 2, 5
   and 12 dial again (after the retries, with the other dial type or the next line mode); any other failure, or the
   player holding cancel past NET_CANCEL_AT, ends with an error. Returns 0 while busy, else NET_STEP_CONNECTED,
   NET_STEP_STOPPED (no device) or NET_STEP_REDIAL. Steps: 0 start, 10 the dial settings, 1 the network code, 2 PPP, 3
   dial, 4 and 5 wait for PPP, 6 up, 7 the bar full; 99 and 100 hang up before dialling again.
   Name: worked out from what it does.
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
        /* Step 0: no device: stop. Else clear the bar (runs on into step 10). */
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
        /* Step 3: find the modem and dial. */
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
        /* Step 4: a short wait before watching PPP. */
        if (*cancelHold > NET_CANCEL_AT) {
            NET_RESET(NET_ERR_CANCELED);
            return 0;
        }
        (*step)++;
        *timer = 29;
        return 0;
    case 5:
        /* Step 5: watch PPP until it is up, moving the bar each second; some errors dial again. */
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
            /* Step 6: up: pick the dial type for next time, set the name servers, note this console's address. */
        case 7:
            /* Step 7: when the bar is full, connected. */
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
        InetSys.unkE = 100;
        InetSys.progress[0] = 100;
        (*step)++;
        _decide_dialtype();
        InetDnsSetAll();
        CpInetPppIfUp(0);
        MyIPAddr = PppStatusv.localAddr;
        return 0;
    case 7:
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
        /* Step 99: hang up (step 100), then dial again. */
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

/* One frame of the Ethernet connection, with a fixed address or by DHCP. Starts the network code and the Ethernet link,
   sets the address (fixed) or waits for DHCP to give one, adds the default route, starts the name lookups and checks
   the link. No link for 450 frames (15 seconds), or a failed DHCP, tries again up to 3 times. A failure, or the player
   holding cancel past NET_CANCEL_AT, ends with an error. Returns 0 while busy, NET_STEP_CONNECTED or NET_STEP_REDIAL.
   Steps: 0 start, 1 wait, 2 the network code, 3 Ethernet (then 10 for a fixed address, 20 for DHCP); 10 to 13 the fixed
   address; 20 to 24 DHCP; 30 the link's status, 31 the bar full; 99 and 100 disconnect before trying again.
   Name: worked out from what it does.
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
        /* Step 0: clear the counts (runs on into step 1). */
        (*step)++;
        *discStep = 0;
        *timer = 0;
        *cancelHold = 0;
        *retries = 0;
        *retries2 = 0;
        return 0;
    case 1:
        /* Step 1: after the wait, start the bar. */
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
            *timer = 150;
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
        /* Step 13: a short wait, then on to the link's status. */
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
            *timer = 90;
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
        /* Step 31: when the bar is full, connected. */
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

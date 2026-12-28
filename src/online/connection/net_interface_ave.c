// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | online > connection > net_interface_ave.c */
/* The network layer's small calls (Capcom's CpInet functions) over AVE, the network adaptor's driver. AVE runs on the
   IOP, the PS2's second processor; each call is an RPC (a request sent to the IOP and answered). The calls cover AVE's
   errors, TCP (connections), DNS (looking a server's name up), PPP (a dial-up modem connection), NDG (the Ethernet
   cable), routes (which machine passes the console's traffic on: the gateway), DHCP (the router handing the console an
   address) and device changes (a cable or modem plugged in or out). Initialized_flags records which parts are started;
   Inet_interface_status says where the connection stands (down, started, connecting, connected, closed or stopping:
   NET_IF_*); Inet_interface_problem_status holds the first problem found while connected. The three modem scripts are
   the lines sent to a modem to set it up ("send" a command, "wait" up to 3 seconds for "OK"). From Monster Hunter 2's
   decomp (mh2-decomp, CC0): src/sub_main/net_if.c.
   Games: Both games.
   Versions: Japanese. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/ave.h"
#include "capcom/net_tcp.h"
#include "capcom/net_sockets.h"
#include "collection_f2.h"
#include "online_lobby_friends_and_mail_decls.h"
#include "net_interface_ave_decls.h"

/* Used by the US and PAL code below only. */
extern char gUsEmptyChat[];             /* the modem script of the US and PAL builds: no text */
typedef struct UsNetDevice {
    s32 deviceId;
    u8 unk4[0x308];
} UsNetDevice;
extern UsNetDevice gUsNetDevices[4];    /* US File 1: 0x343C90 */

char _ConexScriptBase[256] =
    "send \"ATZ\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT&F;+GCI=00;-STE=0\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"ATE0M0L0W2X3&C1&D2%E0S10=50\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT%C3\\\\N3\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT+MS=V34,0,14400,33600,14400,33600\\r\"\n"
    "wait \"OK\\r\\n\",3\n";

char _SuntacScriptBase[256] =
    "send \"ATZ&F\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT*Y162K=8181\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"ATE0M0X3&C1&D2%E0S10=50\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT\\\\N3\\r\"\n"
    "wait \"OK\\r\\n\",3\n"
    "send \"AT&H3&G17\\r\"\n"
    "wait \"OK\\r\\n\",3\n";

const char gModemChatDefault[33] =
    "send \"error!\\r\"\n"
    "wait \"OK\\r\\n\",3\n";


s32 CpInetTerminate(void);

/* Shuts the game's internet calls down: forgets a noted adapter swap (see CpInetDevChanged), marks the connection down,
   turns problem checks back on and drops the main chip's line to AVE, the network program on the PlayStation 2's
   input/output chip (the IOP). Runs when an Ethernet driver is taken out (DeviceRollbackDriver); the player sees
   nothing. Answers 0.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003075C0
s32 CpInetTerminate(void) {
    Inet_device_change_flag = 0;
    Inet_device_change_num = 0;
    Inet_interface_status = NET_IF_DOWN;
    Inet_interface_problem_disable = 0;
    Ave_SifUnBindRpc();
    return 0;
}

/* Passes AVE's answer back unchanged. CpInetTcpOpen and CpInetTcpSend hand AVE's answer back through it; it is a single
   place where errors could be turned into the game's own, though it changes none.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307640
s32 common_error(s32 result) {
    return result;
}

/* Answers nonzero when AVE (the network program on the input/output chip) has finished the last request the main chip
   sent it, so CpInetInterfaceProblem never waits on it while it is busy.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307650
// src: MH1-SYM 0x002352F0
s32 CpInetTcpNbCallEnd(void) {
    return (s16)Ave_SifCallRpcEnd();
}

/* CpInetInterfaceProblemEnable: CpInet stands for network layer.
   CpInetInterfaceProblemEnable (CpInet: the game's internet calls). Turns CpInetInterfaceProblem's checks on (enable
   nonzero) or off. The disc check (DNAS) and the code that loads web pages (HTTP: http_test_01, http_test_10 and
   http_test_12) turn them off while they use the connection themselves. Answers 1 when the checks are now off, else 0.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003076B0
// src: MH1 0x00235350
s32 CpInetInterfaceProblemEnable(s32 enable) {
    return Inet_interface_problem_disable = !enable;
}

#ifdef VERSION_F2_PAL
#define NET_IF_ERR_NO_LINK 3    /* the network device gives no status, or says it has no link */
#endif

/* CpInetInterfaceProblem: CpInet stands for network layer.
   CpInetInterfaceProblem (CpInet: the game's internet calls). Checks that the connection still works and answers its
   problem code: 0 none, 1 the link's status could not be read, 2 the link was lost (the adapter swapped, or the dial-up
   no longer up). The main loop calls it every 32 frames (about once a second, at 30 frames a second) while you are
   online, as does CnInetNetworkAveTcpPoll; a problem leads to the "connection lost" screens. It checks nothing once a
   problem is kept, while the checks are off (CpInetInterfaceProblemEnable) or while AVE is busy. In: the kind of device
   (Ethernet, modem or other dial-up), and 1 when the router gives the address (DHCP), which has a check of its own.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003076D0
// src: MH1 0x00235370
s32 CpInetInterfaceProblem(s32 devType, s32 useDhcp) {
    NetConnInfo info;
    s32 change;
#ifdef VERSION_F2_PAL
    s32 linked;
#endif

    if (Inet_interface_problem_status != 0) {
        return Inet_interface_problem_status;
    }
    if (Inet_interface_problem_disable != 0) {
        return Inet_interface_problem_status;
    }
    if (CpInetTcpNbCallEnd() == 0) {
        return Inet_interface_problem_status;
    }
    switch (devType) {
    case NET_DEV_ETHERNET:
        /* Ethernet: the router's address service fails (CpInetDhcpTimer), or the device changed (CpInetDevChanged). */
        if (useDhcp != 0 && CpInetDhcpTimer() < 0) {
            Inet_interface_problem_status = NET_IF_ERR_QUERY;
            break;
        }
#ifdef VERSION_F2_PAL
        if (CpInetNdgGetStatus(&linked) < 0) {
            Inet_interface_problem_status = NET_IF_ERR_NO_LINK;
            break;
        }
        if (linked == 0) {
            Inet_interface_problem_status = NET_IF_ERR_NO_LINK;
            break;
        }
#endif
        switch (CpInetDevChanged(&change)) {
        case 0:
            break;
        case 1:
            Inet_interface_problem_status = NET_IF_ERR_LINK_LOST;
            break;
        }
        break;
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        /* Modem or other dial-up device: the link could not be read, or is no longer up. */
        if (CpInetPppGetStatus(&info) < 0) {
            Inet_interface_problem_status = NET_IF_ERR_QUERY;
        } else if (info.phase != NET_PPP_PHASE_UP) {
            Inet_interface_problem_status = NET_IF_ERR_LINK_LOST;
        }
        break;
    }
    return Inet_interface_problem_status;
}

/* Stops AVE's network code (TCP, the internet's way of sending data) when the game disconnects (InetDisconnectAll),
   marks it not started and the connection down, and forgets any noted problem. Answers AVE's result.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307910
// src: MH1 0x002359D0
s16 CpInetTcpTerminate(void) {
    s16 result = Ave_TcpTerminate();

    Initialized_flags[NET_STARTED_IF] = 0;
    Inet_interface_status = NET_IF_DOWN;
    Inet_interface_problem_status = 0;
    return result;
}

/* CpInetTcpSend: CpInet stands for network layer.
   CpInetTcpSend (CpInet: the game's internet calls). Sends len bytes of data down connection sock (the number
   CpInetTcpOpen gave). The lobby's messages and the online game's messages to the other players (mcsls_send) go out
   through it. Answers a negative number from AVE on an error, or the count of bytes sent (AVE's 0 is taken as all len
   bytes sent). Runs each time the game sends to the lobby server.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307C10
// src: MH1 0x00235880
s32 CpInetTcpSend(s32 sock, void *data, s16 len) {
    /* Code note: AVE's answer is cut to a two-byte number here, as the original does. */
    s32 result = common_error((s16)Ave_TcpSend(sock, data, len));

    if (result < 0) {
        return result;
    }
    if (result == 0) {
        result = len;
    }
    return result;
}

/* Starts AVE's name lookup (DNS: asking a name server to turn a server's name into its number address), with the home
   network's own name (its domain) and the number addresses of two name servers, and marks DNS started. The game calls
   it when it connects, and the disc check before it starts. Answers AVE's result; a failed call to AVE (-0x21) and
   AVE's -1 both become -1, "error".
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307D00
// src: MH1 0x00235A10
s32 CpInetDnsInitialize(char *domain, s32 primaryDns, s32 secondaryDns) {
    s32 result = Ave_DnsInit(domain, primaryDns, secondaryDns);

    switch (result) {
#ifndef VERSION_F1_US   /* those builds' calls never give it */
    case AVE_ERR_RPC:
#endif
    case -1:
        result = NET_DNS_ERROR;
        break;
    }
    Initialized_flags[NET_STARTED_DNS] = 1;
    return result;
}

/* CpInetDnsDispose: CpInet stands for network layer.
   CpInetDnsDispose (CpInet: the game's internet calls). Stops AVE's name lookup (DNS, which turns server names into
   number addresses) when the game disconnects or the disc check ends, and marks DNS not started. Answers AVE's result;
   a failed call to AVE (-0x21) and AVE's -1 both become -1, "error".
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307D60
// src: MH1 0x00235A70
s32 CpInetDnsDispose(void) {
    s32 result = Ave_DnsDisp();

    switch (result) {
#ifndef VERSION_F1_US
    case AVE_ERR_RPC:
#endif
    case -1:
        result = NET_DNS_ERROR;
        break;
    }
    Initialized_flags[NET_STARTED_DNS] = 0;
    return result;
}

/* CpInetDnsLookUp: CpInet stands for network layer.
   CpInetDnsLookUp (CpInet: the game's internet calls). Asks whether a name lookup has its answer yet. id is the ticket
   number CpInetDnsGetTicket gave when the lookup was asked for; when the answer has come, the number address is in
   *addr. Answers 1 with the address; -3 while still waiting; -2 when the name has no address (the caller gives up); -1
   when AVE failed. AVE's own codes (-2, -6, -1 and -0x21) are turned into these; any other AVE answer is passed on as
   it is. InetDnsGetIPAddress asks it each frame while it looks up the lobby server.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307E60
// src: MH1 0x00235B70
s32 CpInetDnsLookUp(s16 id, s32 *addr) {
    s32 result = Ave_DnsLookUp(id, addr);

    switch (result) {
#ifndef VERSION_F1_US
    case AVE_ERR_RPC:
        result = NET_DNS_ERROR;
        break;
#endif
    case -1:
        result = NET_DNS_ERROR;
        break;
    case -6:
        result = NET_DNS_FAILED;
        break;
    case AVE_DNS_PENDING:
        result = NET_DNS_PENDING;
        break;
    }
    return result;
}

/* CpInetPppGetDns: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   CpInetPppGetDns (CpInet: the game's internet calls; Ppp: dial-up, PPP). Reads the dial-up link's details from AVE
   into six 4-byte numbers at out: the console's address, a number not known yet, the two name servers' addresses (DNS:
   the computers that turn server names into number addresses), and two more numbers not known yet. The connection
   set-up (InetDnsSetAll) calls it to learn the name servers the dial-up link gave. Answers AVE's result; out is not
   touched on an error.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307F40
// src: MH1 0x00235C50
s32 CpInetPppGetDns(s32 *out) {
    AveInfo info;
    AveInfoSub *sub;
    s16 result;

    result = Ave_PppStatus(&info);
    if (result < 0) {
        return result;
    }
    out[0] = info.localAddr;
    out[1] = info.unk0;
    sub = &info.sub;
    out[2] = sub->primaryDns;
    out[3] = sub->secondaryDns;
    out[4] = sub->unk8;
    out[5] = sub->unkC;
    return result;
}

#if defined(VERSION_F1_US) || defined(VERSION_F2_US) || defined(VERSION_F2_PAL)
/* CpInetPppGetATScript: network layer, dial-up connection (PPP) get at script.
   The US and PAL builds have no modem scripts: both are the same empty text.
   Games: Both games.
   Versions: File 1's USA releases only; File 2's USA and PAL releases only. */
s32 CpInetPppGetATScript(s32 devType, s32 driver, s32 unused2, s32 unused3, char **chats) {
    chats[0] = gUsEmptyChat;
    chats[1] = gUsEmptyChat;
    return 0;
}
#else

/* CpInetPppGetATScript: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   CpInetPppGetATScript (CpInet: the game's internet calls; Ppp: dial-up, PPP). Gives the two modem scripts for a
   device. A modem script is the list of commands the game types to a modem to set it up before dialling ("ATZ" resets
   it), each followed by a wait for the modem's "OK" (see _ConexScriptBase at the top). The second script is always
   empty. For a USB modem the first is the script for its maker: the Conexant one for both Conexant modems, the Suntac
   one for Suntac's (NET_MODEM_OSTMDM), and for any other a script that sends "error!". Ethernet gets two empty scripts;
   another dial-up device leaves chats (the two script slots) untouched. The third and fourth numbers are not read. The
   dial-up job (prot_00) calls it before it dials. Answers 0.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese; not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307FC0
// src: MH1 0x00235CD0
s32 CpInetPppGetATScript(s32 devType, s32 driver, s32 unused2, s32 unused3, char **chats) {
    switch (devType) {
    case NET_DEV_MODEM:
        PppAtScript0[0] = 0;
        switch (driver) {
        case NET_MODEM_CXTMDM:
        case NET_MODEM_CXTMDM_B:
            strcat(PppAtScript0, _ConexScriptBase);
            break;
        case NET_MODEM_OSTMDM:
            strcat(PppAtScript0, _SuntacScriptBase);
            break;
        default:
            sprintf(PppAtScript0, (char *)gModemChatDefault);
            break;
        }
        PppAtScript1[0] = 0;
        chats[0] = PppAtScript0;
        chats[1] = PppAtScript1;
        break;
    case NET_DEV_PPP_OTHER:
        break;
    case NET_DEV_ETHERNET:
        PppAtScript0[0] = 0;
        PppAtScript1[0] = 0;
        chats[0] = PppAtScript0;
        chats[1] = PppAtScript1;
        break;
    }
    return 0;
}
#endif

/* CpInetPppIfDown: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   CpInetPppIfDown (CpInet: the game's internet calls; Ppp: dial-up, PPP). Marks the dial-up connection closed when the
   game hangs up (InetDisconnectAll): clears the "connected" mark and sets the status to "closed". Answers 0.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308430
// src: MH1 0x00236140
s32 CpInetPppIfDown(s32 unused0) {
    Initialized_flags[NET_STARTED_CONNECTED] = 0;
    Inet_interface_status = NET_IF_CLOSED;
    return 0;
}

/* CpInetNdgStart (CpInet: the game's internet calls; Ndg: the network cable, Ethernet). Starts the Ethernet link with
   the cable's speed setting from the network settings (NdgNegoMode) and marks the connection as connecting. The
   connection steps call it when you go online by cable. Answers AVE's result.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308730
// src: MH1 0x00236440
s32 CpInetNdgStart(s32 phyMode) {
    s16 result = Ave_NdgStart(phyMode);

    Inet_interface_status = NET_IF_CONNECTING;
    return result;
}

/* CpInetNdgIfDown (CpInet: the game's internet calls; Ndg: the network cable, Ethernet). Closes the Ethernet connection
   when the game disconnects (InetDisconnectAll): asks AVE to forget the console's address, clears the "connected" mark
   and marks it closed. Answers 0.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003087D0
// src: MH1 0x002364E0
s32 CpInetNdgIfDown(s32 unused0) {
    Ave_Ifdown();
    Initialized_flags[NET_STARTED_CONNECTED] = 0;
    Inet_interface_status = NET_IF_CLOSED;
    return 0;
}

/* CpInetRouteAdd: CpInet stands for network layer.
   CpInetRouteAdd (CpInet: the game's internet calls). Adds a route: tells AVE that data for dest goes out through
   gateway, the router (the box that passes the console's data on to the internet). The Ethernet job (prot_01) passes 0
   as dest, which stands for every address, and the router's address, so all the console's traffic goes through the
   router. Marks the route set. Answers AVE's result, or -1 on an error (the mark then stays as it was). Called while
   the network connection is set up (prot_01).
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003088B0
// src: MH1 0x002365C0
s32 CpInetRouteAdd(s32 dest, s32 gateway) {
    s16 result = Ave_RouteAdd(dest, gateway);

    if (result < 0) {
        return -1;
    }
    Initialized_flags[NET_STARTED_ROUTE] = 1;
    return result;
}

/* Takes away the route CpInetRouteAdd set (data for dest going out through gateway, the router) when the game
   disconnects (InetDisconnectAll), and marks the route not set. Answers AVE's result, or -1 on an error (the mark then
   stays as it was).
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308900
// src: MH1 0x00236610
s32 CpInetRouteDel(s32 dest, s32 gateway) {
    s16 result = Ave_RouteDel(dest, gateway);

    if (result < 0) {
        return -1;
    }
    Initialized_flags[NET_STARTED_ROUTE] = 0;
    return result;
}

/* CpInetDhcpDispose: CpInet stands for network layer, Dhcp for automatic network address (DHCP).
   CpInetDhcpDispose (CpInet: the game's internet calls; Dhcp: the router handing out addresses, DHCP). Stops AVE's DHCP
   part (the one that asks the router for an address) and marks it not started. The game calls it when it disconnects or
   a connection try fails; the player sees nothing. Answers 0.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308970
// src: MH1 0x00236680
s32 CpInetDhcpDispose(void) {
    Ave_DhcpDisp();
    Initialized_flags[NET_STARTED_DHCP] = 0;
    return 0;
}

/* CpInetDhcpTimer: CpInet stands for network layer, Dhcp for automatic network address (DHCP).
   CpInetDhcpTimer (CpInet: the game's internet calls; Dhcp: the router handing out addresses, DHCP). Answers AVE's DHCP
   state, in AVE's own numbers: negative on a failure, 3 once the router has given an address (the Ethernet job waits
   for 3). Despite "Timer" in its name it only reads the state; AVE keeps its own clock for the request.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003089D0
// src: MH1-SYM 0x002366E0
s32 CpInetDhcpTimer(void) {
    return Ave_DhcpTimer();
}

/* Checks whether the network adapter changed (AVE has new details about an adapter: one plugged in or out). A change
   AVE reports is noted, and answered again, until CpInetDevGetStatus reads the new adapter. Answers 1 with AVE's count
   of adapter details in *out, 0 when nothing changed, or AVE's other result. CpInetInterfaceProblem and _device_check
   call it for Ethernet.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308AC0
// src: MH1 0x002367D0
s32 CpInetDevChanged(s32 *out) {
    s32 result;

    if (Inet_device_change_flag != 0) {
        *out = Inet_device_change_num;
        return 1;
    }
    result = Ave_DgGetDeviceInfoNum(out);
    if (result != 0) {
        Inet_device_change_flag = 1;
        Inet_device_change_num = *out;
    }
    return result;
}

#ifdef VERSION_F1_US
/* The US and PAL builds read every device's record (up to four) and give the id of record number query.
   Games: File 1 only.
   Versions: The USA releases only. */
s32 CpInetDevGetStatus(s32 query, s32 *deviceId) {
    s16 result;

    Inet_device_change_flag = 0;
    Inet_device_change_num = 0;
    result = Ave_DgGetDeviceInfo(gUsNetDevices, 4);
    *deviceId = gUsNetDevices[query].deviceId;
    return result;
}
#else

/* Forgets the noted adapter change and asks AVE about an adapter: its number goes in *deviceId; the other two numbers
   AVE gives are not kept. query picks which adapter (_device_check passes 0, the first). Answers AVE's result (above 0
   when a record was read). Called while the game checks the network device.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese; not in File 1's USA releases. */
// src: MH2 0x00308B30
// src: MH1 0x00236840
s32 CpInetDevGetStatus(s32 query, s32 *deviceId) {
    s32 unk4;
    s32 unk8;

    Inet_device_change_flag = 0;
    Inet_device_change_num = 0;
    return Ave_DgGetDeviceInfo(query, deviceId, &unk4, &unk8);
}
#endif

/* Takes the lock on the game's sockets (the BSD-style network calls the web-page code, HTTP, uses: hence "http" in the
   name). The lock is a semaphore: only one job at a time may hold it, so a job waits here if another has it. Called
   before each socket and name lookup job.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308BA0
// src: MH1-SYM 0x002368C0
void wait_http_static_sema(void) {
    WaitSema(Inet_http_static_sema);
}

/* Gives the lock on the game's sockets (the web-page code's network calls) back so a waiting job can take it. Called
   after each socket and name lookup job.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308BB0
// src: MH1-SYM 0x002368D0
void signal_http_static_sema(void) {
    SignalSema(Inet_http_static_sema);
}

/* CpInetInterfaceGetStatus: CpInet stands for network layer.
   CpInetInterfaceGetStatus (CpInet: the game's internet calls). Answers where the connection stands: 0 down, 1 started,
   2 connecting, 3 connected, 4 closed, 5 stopping; the connection steps read it while they connect and disconnect.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
s32 CpInetInterfaceGetStatus(void) {
    return Inet_interface_status;
}

/* CpInetGetStatus: CpInet stands for network layer.
   CpInetGetStatus (CpInet: the game's internet calls). Answers the connection's kept problem code (0 when there is
   none); the screens that watch the connection read it to show "connection lost". CpInetInterfaceGetStatus gives the
   status instead. Called every frame by the screens that watch the connection.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002354B0
s32 CpInetGetStatus(void) {
    return Inet_interface_problem_status;
}

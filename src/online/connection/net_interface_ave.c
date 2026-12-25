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

/* Shuts the network layer down when the game leaves online play: clears the kept device change, marks the connection
   down, turns problem checks back on and drops the link to AVE on the IOP. Answers 0. Name: from the game's symbols
   (Monster Hunter 1's symbol table).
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

/* Passes AVE's answer through unchanged; the CpInet calls hand AVE's answer back through it. Name: from the game's
   symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307640
s32 common_error(s32 result) {
    return result;
}

/* Answers nonzero when AVE has no request still running on the IOP, so CpInetInterfaceProblem never waits on a busy
   driver. Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307650
// src: MH1-SYM 0x002352F0
s32 CpInetTcpNbCallEnd(void) {
    return (s16)Ave_SifCallRpcEnd();
}

/* CpInetInterfaceProblemEnable: CpInet stands for network layer.
   Turns CpInetInterfaceProblem's checks on (enable nonzero) or off. The disc check and the web pages turn them off
   while they hold the connection themselves. Answers 1 when the checks are now off, else 0. Name: from the game's
   symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003076B0
// src: MH1 0x00235350
s32 CpInetInterfaceProblemEnable(s32 enable) {
    return Inet_interface_problem_disable = !enable;
}

/* CpInetInterfaceProblem: CpInet stands for network layer.
   Checks that the connection still works and answers its problem code (0 for none, else NET_IF_ERR_*). The main loop
   calls it every 32 frames (about twice a second) while you are online; a problem leads to the "connection lost"
   screens. It checks nothing once a problem is kept, while the checks are off (CpInetInterfaceProblemEnable) or while
   AVE is busy. devType is the kind of device (NET_DEV_*); useDhcp is set when the router gives the address. Name: from
   the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003076D0
// src: MH1 0x00235370
s32 CpInetInterfaceProblem(s32 devType, s32 useDhcp) {
    NetConnInfo info;
    s32 change;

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

/* Stops AVE's network part when the game disconnects, marks it not started and the connection down, and forgets any
   kept problem. Answers AVE's result. Name: from the game's symbols (Monster Hunter 1's symbol table).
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
   Sends len bytes of data on AVE connection sock. The lobby's messages and the sockets send through it. Answers a
   negative AVE error, or the count sent (AVE's 0 is taken as all len bytes sent). Name: from the game's symbols
   (Monster Hunter 1's symbol table).
   Runs each time the game sends to the lobby server.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307C10
// src: MH1 0x00235880
s32 CpInetTcpSend(s32 sock, void *data, s16 len) {
    /* match: the caller reads the result as 16 bits (the cast), though Ave_TcpSend hands back a full word. */
    s32 result = common_error((s16)Ave_TcpSend(sock, data, len));

    if (result < 0) {
        return result;
    }
    if (result == 0) {
        result = len;
    }
    return result;
}

/* Starts AVE's name lookup with the network's domain name and two DNS servers (number addresses), and marks DNS
   started. The game calls it when it connects, and the disc check before it starts. Answers AVE's result, with
   AVE_ERR_RPC and -1 both made NET_DNS_ERROR. Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307D00
// src: MH1 0x00235A10
s32 CpInetDnsInitialize(char *domain, s32 primaryDns, s32 secondaryDns) {
    s32 result = Ave_DnsInit(domain, primaryDns, secondaryDns);

    switch (result) {
    case AVE_ERR_RPC:
    case -1:
        result = NET_DNS_ERROR;
        break;
    }
    Initialized_flags[NET_STARTED_DNS] = 1;
    return result;
}

/* CpInetDnsDispose: CpInet stands for network layer.
   Stops AVE's name lookup when the game disconnects or the disc check ends, and marks DNS not started. Answers AVE's
   result, with AVE_ERR_RPC and -1 both made NET_DNS_ERROR. Name: from the game's symbols (Monster Hunter 1's symbol
   table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307D60
// src: MH1 0x00235A70
s32 CpInetDnsDispose(void) {
    s32 result = Ave_DnsDisp();

    switch (result) {
    case AVE_ERR_RPC:
    case -1:
        result = NET_DNS_ERROR;
        break;
    }
    Initialized_flags[NET_STARTED_DNS] = 0;
    return result;
}

/* CpInetDnsLookUp: CpInet stands for network layer.
   Asks whether lookup id has its answer yet; when it has, the address is in *addr. Answers 1 with the address,
   NET_DNS_PENDING (-3; AVE's -2) while waiting, NET_DNS_FAILED (-2; AVE's -6) or NET_DNS_ERROR (-1; AVE_ERR_RPC or -1);
   any other AVE answer is passed on as it is. The connection steps poll it while they find the game's servers. Name:
   from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00307E60
// src: MH1 0x00235B70
s32 CpInetDnsLookUp(s16 id, s32 *addr) {
    s32 result = Ave_DnsLookUp(id, addr);

    switch (result) {
    case AVE_ERR_RPC:
        result = NET_DNS_ERROR;
        break;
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
   Reads the dial-up link's details (Ave_PppStatus) into out[0] to out[5]: the console's address, a second word of the
   same size, the two DNS servers and two more words. The connection set-up calls it to learn the DNS servers the modem
   link gave. Answers AVE's result; out is not touched on an error. Name: from the game's symbols (Monster Hunter 1's
   symbol table).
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

/* CpInetPppGetATScript: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Gives the two modem scripts for a device (the second is always empty). For a modem (NET_DEV_MODEM) the first is the
   script for its driver: the Conexant one for both Conexant modems, the Suntac one for NET_MODEM_OSTMDM, and for any
   other a script that sends "error!". Ethernet gets two empty scripts; NET_DEV_PPP_OTHER leaves chats untouched.
   unused2 and unused3 are not read. The connection steps call it before they dial. Answers 0. Name: from the game's
   symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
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

/* CpInetPppIfDown: CpInet stands for network layer, Ppp for dial-up connection (PPP).
   Marks the dial-up connection closed when the game hangs up: clears the "connected" flag and sets the status to
   NET_IF_CLOSED. Answers 0. Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308430
// src: MH1 0x00236140
s32 CpInetPppIfDown(s32 unused0) {
    Initialized_flags[NET_STARTED_CONNECTED] = 0;
    Inet_interface_status = NET_IF_CLOSED;
    return 0;
}

/* CpInetNdgStart: CpInet stands for network layer, Ndg for Ethernet (NDG).
   Starts the Ethernet link in link mode phyMode (the cable's speed setting) and marks the connection as connecting. The
   connection steps call it when you go online by cable. Answers AVE's result. Name: from the game's symbols (Monster
   Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308730
// src: MH1 0x00236440
s32 CpInetNdgStart(s32 phyMode) {
    s16 result = Ave_NdgStart(phyMode);

    Inet_interface_status = NET_IF_CONNECTING;
    return result;
}

/* CpInetNdgIfDown: CpInet stands for network layer, Ndg for Ethernet (NDG).
   Closes the Ethernet connection when the game disconnects: clears the console's address (Ave_Ifdown), clears the
   "connected" flag and marks it closed. Answers 0. Name: from the game's symbols (Monster Hunter 1's symbol table).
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
   Adds a route to dest through gateway (the connection steps pass 0, every address, and the gateway the router gave)
   and marks the route set. Answers AVE's result, or -1 on an error (the flag then stays as it was). Name: from the
   game's symbols (Monster Hunter 1's symbol table).
   Called while the network connection is set up (prot_01).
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

/* Deletes the route to dest through gateway when the game disconnects, and marks the route not set. Answers AVE's
   result, or -1 on an error (the flag then stays as it was). Name: from the game's symbols (Monster Hunter 1's symbol
   table).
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
   Stops AVE's DHCP part (the one that asks the router for an address) and marks it not started. The game calls it when
   it disconnects or a connection try fails. Answers 0. Name: from the game's symbols (Monster Hunter 1's symbol table).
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
   Answers AVE's DHCP state: negative on a failure, 3 once the router has given an address (the cable connection steps
   wait for 3). Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x003089D0
// src: MH1-SYM 0x002366E0
s32 CpInetDhcpTimer(void) {
    return Ave_DhcpTimer();
}

/* Checks for a device change (AVE has a new device record: a cable or adaptor plugged in or out). A change read from
   AVE is kept, and answered again, until CpInetDevGetStatus takes it. Answers 1 with AVE's record count in *out, 0 when
   there is none, or AVE's other result. CpInetInterfaceProblem calls it for Ethernet. Name: from the game's symbols
   (Monster Hunter 1's symbol table).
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

/* Forgets the kept device change and reads AVE's device record (Ave_DgGetDeviceInfo): the device's id goes in
   *deviceId; the other two words are not kept. query is passed to AVE (the connection steps pass 0). Answers AVE's
   result (above 0 when a record was read). Name: from the game's symbols (Monster Hunter 1's symbol table).
   Called while the game checks the network device.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308B30
// src: MH1 0x00236840
s32 CpInetDevGetStatus(s32 query, s32 *deviceId) {
    s32 unk4;
    s32 unk8;

    Inet_device_change_flag = 0;
    Inet_device_change_num = 0;
    return Ave_DgGetDeviceInfo(query, deviceId, &unk4, &unk8);
}

/* Takes the socket layer's lock (a semaphore: only one job at a time may hold it), waiting if another job has it. Name:
   from the game's symbols (Monster Hunter 1's symbol table).
   Called before each socket and name lookup job.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308BA0
// src: MH1-SYM 0x002368C0
void wait_http_static_sema(void) {
    WaitSema(Inet_http_static_sema);
}

/* Gives the socket layer's lock back so a waiting job can take it. Name: from the game's symbols (Monster Hunter 1's
   symbol table).
   Called after each socket and name lookup job.
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308BB0
// src: MH1-SYM 0x002368D0
void signal_http_static_sema(void) {
    SignalSema(Inet_http_static_sema);
}

/* CpInetInterfaceGetStatus: CpInet stands for network layer.
   Answers the connection's status (down, started, connecting, connected, closed or stopping: NET_IF_*); the connection
   steps read it while they connect and disconnect. Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
s32 CpInetInterfaceGetStatus(void) {
    return Inet_interface_status;
}

/* CpInetGetStatus: CpInet stands for network layer.
   Answers the connection's kept problem code (0 when there is none); the screens that watch the connection read it to
   show "connection lost". CpInetInterfaceGetStatus gives the status instead. Name: from the game's symbols (Monster
   Hunter 1's symbol table).
   Called every frame by the screens that watch the connection.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002354B0
s32 CpInetGetStatus(void) {
    return Inet_interface_problem_status;
}

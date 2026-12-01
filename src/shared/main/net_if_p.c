// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_if.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define gModemInitChat PppAtScript0
#define gModemChat2 PppAtScript1
#define gModemChatOst _SuntacScriptBase
#define gModemChatCxt _ConexScriptBase
#define NetSock_Unlock signal_http_static_sema
#define NetSock_Lock wait_http_static_sema
#define NetIf_AckEvent CpInetDevSelect
#define NetDhcp_GetState CpInetDhcpTimer
#define NetTcp_Open CpInetTcpOpen
#define NetIf_GetState CpInetInterfaceGetStatus
#define NetTcp_IsIdle CpInetTcpNbCallEnd
#define NetTcp_Term CpInetTerminate
#define AveTcp_Send Ave_TcpSend
#define AveDhcp_GetState Ave_DhcpTimer
#define AveDhcp_Term Ave_DhcpDisp
#define AveDns_Init Ave_DnsInit
#define AveDns_LookUp Ave_DnsLookUp
#define AveDns_Term Ave_DnsDisp
#define AveEth_Start Ave_NdgStart
#define AveIf_ClearAddress Ave_Ifdown
#define AveIf_Down Ave_TcpTerminate
#define AveIf_GetEvent Ave_DgGetDeviceInfo
#define AveIf_PollEvent Ave_DgGetDeviceInfoNum
#define AvePpp_GetStatus Ave_PppStatus
#define AveRoute_Add Ave_RouteAdd
#define AveRoute_Delete Ave_RouteDel
#define AveWrap_Bind Ave_SifUnBindRpc
#define AveWrap_IsIdle Ave_SifCallRpcEnd
#define NetDhcp_Term CpInetDhcpDispose
#define NetDns_Init CpInetDnsInitialize
#define NetDns_LookUp CpInetDnsLookUp
#define NetDns_Term CpInetDnsDispose
#define NetEth_ClearAddress CpInetNdgIfDown
#define NetEth_Start CpInetNdgStart
#define NetIf_Down CpInetTcpTerminate
#define NetIf_GetEvent CpInetDevGetStatus
#define NetIf_PollError CpInetInterfaceProblem
#define NetIf_PollEvent CpInetDevChanged
#define NetIf_SetErrorCheck CpInetInterfaceProblemEnable
#define NetModem_GetChat CpInetPppGetATScript
#define NetPpp_GetInfo CpInetPppGetDns
#define NetPpp_GetStatus CpInetPppGetStatus
#define NetPpp_SetClosed CpInetPppIfDown
#define NetRoute_Add CpInetRouteAdd
#define NetRoute_Delete CpInetRouteDel
#define NetTcp_Init NetTcp_Term
#define NetTcp_Result common_error
#define NetTcp_Send CpInetTcpSend
#define gNetEventPending Inet_device_change_flag
#define gNetIfError Inet_interface_problem_status
#define gNetIfNoErrorCheck Inet_interface_problem_disable
#define gNetIfStarted Initialized_flags
#define gNetIfState Inet_interface_status
#define gNetPendingEvent Inet_device_change_num
#define gNetSockSema Inet_http_static_sema

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/ave.h"
#include "mh2/net_tcp.h"
#include "mh2/net_sockets.h"

extern char gModemInitChat[256];
extern char gModemChat2[256];
extern u8 gNetIfStarted[NET_STARTED_COUNT];
extern s32 gNetIfError;
extern s32 gNetIfNoErrorCheck;
extern s32 gNetIfState;
extern s32 gNetPendingEvent;
extern u8 gNetEventPending;

extern char gModemChatCxt[256];
extern char gModemChatOst[256];
extern char gModemChatDefault[33];

s32 AvePpp_SetOption(s16 a, s16 len, void *src);
s16 AveDns_Request(char *name);
char *strcat(char *dst, char *src);
s32 sprintf(char *dst, char *fmt, ...);


/*
 * Clears the pending network event, the connection state (gNetIfState)
 * and the error-check switch, then binds the AVE wrapper's RPC client
 * (AveWrap_Bind). Returns 0.
 */
// src: MH2 0x003075C0
s32 NetTcp_Init(void) {
    gNetEventPending = 0;
    gNetPendingEvent = 0;
    gNetIfState = NET_IF_DOWN;
    gNetIfNoErrorCheck = 0;
    AveWrap_Bind();
    return 0;
}

s32 NetTcp_Term(void);


/*
 * Passes an AVE result code through unchanged; every NetTcp_* call
 * returns its AVE result through it.
 */
// src: MH2 0x00307640
s32 NetTcp_Result(s32 result) {
    return result;
}


/*
 * Returns nonzero when the AVE wrapper has no RPC call in flight
 * (AveWrap_IsIdle), taken as an s16.
 */
// src: MH2 0x00307650
// src: MH1-SYM 0x002352F0
s32 NetTcp_IsIdle(void) {
    return (s16)AveWrap_IsIdle();
}

s32 NetIf_IsConnected(void);

s32 NetIf_GetState(void);


/*
 * Turns NetIf_PollError's checks on (enable nonzero) or off. Returns the
 * new value of gNetIfNoErrorCheck (1 when off).
 */
// src: MH2 0x003076B0
// src: MH1 0x00235350
s32 NetIf_SetErrorCheck(s32 enable) {
    return gNetIfNoErrorCheck = !enable;
}


/*
 * Checks the connection and returns gNetIfError. Does nothing once an
 * error is set, while the checks are off (NetIf_SetErrorCheck) or while
 * the AVE wrapper is busy. devType is the device type (NET_DEV_*). For
 * Ethernet: NET_IF_ERR_QUERY when useDhcp is set and NetDhcp_GetState
 * fails, NET_IF_ERR_LINK_LOST when an interface event is waiting
 * (NetIf_PollEvent). For a modem or other PPP device:
 * NET_IF_ERR_QUERY when NetPpp_GetStatus fails, NET_IF_ERR_LINK_LOST when
 * the PPP phase is not NET_PPP_PHASE_UP. The main loop calls it every 32
 * frames while connected.
 */
// src: MH2 0x003076D0
// src: MH1 0x00235370
s32 NetIf_PollError(s32 devType, s32 useDhcp) {
    NetConnInfo info;
    s32 event;

    if (gNetIfError != 0) {
        return gNetIfError;
    }
    if (gNetIfNoErrorCheck != 0) {
        return gNetIfError;
    }
    if (NetTcp_IsIdle() == 0) {
        return gNetIfError;
    }
    switch (devType) {
    case NET_DEV_ETHERNET:
        if (useDhcp != 0 && NetDhcp_GetState() < 0) {
            gNetIfError = NET_IF_ERR_QUERY;
            break;
        }
        switch (NetIf_PollEvent(&event)) {
        case 0:
            break;
        case 1:
            gNetIfError = NET_IF_ERR_LINK_LOST;
            break;
        }
        break;
    case NET_DEV_MODEM:
    case NET_DEV_PPP_OTHER:
        if (NetPpp_GetStatus(&info) < 0) {
            gNetIfError = NET_IF_ERR_QUERY;
        } else if (info.phase != NET_PPP_PHASE_UP) {
            gNetIfError = NET_IF_ERR_LINK_LOST;
        }
        break;
    }
    return gNetIfError;
}

s32 NetIf_GetError(void);

s16 NetIf_Up(s32 devType, s32 driver);


/*
 * Takes the AVE interface down, clears its started flag, sets gNetIfState
 * to NET_IF_DOWN and clears gNetIfError. Returns AveIf_Down's result.
 */
// src: MH2 0x00307910
// src: MH1 0x002359D0
s16 NetIf_Down(void) {
    s16 result = AveIf_Down();

    gNetIfStarted[NET_STARTED_IF] = 0;
    gNetIfState = NET_IF_DOWN;
    gNetIfError = 0;
    return result;
}

s32 NetTcp_Open(NetAddr *dest);

s32 NetTcp_GetOptions(s32 sock, s32 *opts);

s32 NetTcp_SetOptions(s32 sock, s32 *opts);

s32 NetTcp_Status(s32 sock, NetTcpStatus *status);

s32 NetTcp_Recv(s32 sock, void *buf, s16 len);


/*
 * Sends len bytes of data on sock. Returns a negative AVE error, or the
 * count sent, with AVE's 0 taken as all len bytes sent.
 */
// src: MH2 0x00307C10
// src: MH1 0x00235880
s32 NetTcp_Send(s32 sock, void *data, s16 len) {
    s32 result = NetTcp_Result(AveTcp_Send(sock, data, len));

    if (result < 0) {
        return result;
    }
    if (result == 0) {
        result = len;
    }
    return result;
}

s32 NetTcp_Abort(s32 sock);

s32 NetTcp_Delete(s32 *sock);


/*
 * Starts the resolver with the domain name and two DNS servers
 * (AveDns_Init) and marks DNS started. Returns AVE's result, with
 * AVE_ERR_RPC and -1 both made NET_DNS_ERROR.
 */
// src: MH2 0x00307D00
// src: MH1 0x00235A10
s32 NetDns_Init(char *domain, s32 primaryDns, s32 secondaryDns) {
    s32 result = AveDns_Init(domain, primaryDns, secondaryDns);

    switch (result) {
    case AVE_ERR_RPC:
    case -1:
        result = NET_DNS_ERROR;
        break;
    }
    gNetIfStarted[NET_STARTED_DNS] = 1;
    return result;
}


/*
 * Stops the resolver and clears its started flag. Returns AVE's result,
 * with AVE_ERR_RPC and -1 both made NET_DNS_ERROR.
 */
// src: MH2 0x00307D60
// src: MH1 0x00235A70
s32 NetDns_Term(void) {
    s32 result = AveDns_Term();

    switch (result) {
    case AVE_ERR_RPC:
    case -1:
        result = NET_DNS_ERROR;
        break;
    }
    gNetIfStarted[NET_STARTED_DNS] = 0;
    return result;
}

s32 NetDns_Request(char *name);

s32 NetDns_Free(s16 id);


/*
 * Asks for lookup id's answer; on success the address is in *addr.
 * Returns 1 with the address, NET_DNS_PENDING (-3, AVE's -2) while
 * waiting, NET_DNS_FAILED (-2, AVE's -6) or NET_DNS_ERROR (-1, AVE_ERR_RPC
 * or -1); any other AVE value is returned as it is.
 */
// src: MH2 0x00307E60
// src: MH1 0x00235B70
s32 NetDns_LookUp(s16 id, s32 *addr) {
    s32 result = AveDns_LookUp(id, addr);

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

s32 NetPpp_Init(void);

s16 NetPpp_SetOption1(void *src);


/*
 * Reads the PPP link's details (AvePpp_GetStatus) into out[0-5]: the
 * local address, a second address-sized word, the two DNS servers and
 * two more words. Returns AVE's result; out is untouched on an error.
 */
// src: MH2 0x00307F40
// src: MH1 0x00235C50
s32 NetPpp_GetInfo(s32 *out) {
    AveInfo info;
    AveInfoSub *sub;
    s16 result;

    result = AvePpp_GetStatus(&info);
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


/*
 * Gives the modem chat scripts for a device: out[0] = gModemInitChat,
 * out[1] = gModemChat2 (always empty). For a modem (NET_DEV_MODEM) the
 * first holds the script for its driver: one for drivers NET_DRV_CXTMDM
 * and 5, one for NET_DRV_OSTMDM, a third for any other. Ethernet gets
 * two empty scripts; NET_DEV_PPP_OTHER leaves out untouched. unused2 and
 * unused3 are not read. Returns 0.
 */
// src: MH2 0x00307FC0
// src: MH1 0x00235CD0
s32 NetModem_GetChat(s32 devType, s32 driver, s32 unused2, s32 unused3, char **chats) {
    switch (devType) {
    case NET_DEV_MODEM:
        gModemInitChat[0] = 0;
        switch (driver) {
        case NET_DRV_CXTMDM:
        case NET_DRV_SMAP:
            strcat(gModemInitChat, gModemChatCxt);
            break;
        case NET_DRV_OSTMDM:
            strcat(gModemInitChat, gModemChatOst);
            break;
        default:
            sprintf(gModemInitChat, gModemChatDefault);
            break;
        }
        gModemChat2[0] = 0;
        chats[0] = gModemInitChat;
        chats[1] = gModemChat2;
        break;
    case NET_DEV_PPP_OTHER:
        break;
    case NET_DEV_ETHERNET:
        gModemInitChat[0] = 0;
        gModemChat2[0] = 0;
        chats[0] = gModemInitChat;
        chats[1] = gModemChat2;
        break;
    }
    return 0;
}

s32 NetPpp_GetLinkState(void);

s32 NetPpp_Connect(NetDialArg *arg);

s32 NetPpp_SetConnected(s32 unused0);


/*
 * Clears the connected flag and sets gNetIfState to NET_IF_CLOSED.
 * Returns 0.
 */
// src: MH2 0x00308430
// src: MH1 0x00236140
s32 NetPpp_SetClosed(s32 unused0) {
    gNetIfStarted[NET_STARTED_CONNECTED] = 0;
    gNetIfState = NET_IF_CLOSED;
    return 0;
}

s32 NetPpp_GetStatus(NetConnInfo *out);

s32 NetPpp_Disconnect(s32 unused0);

s32 NetPpp_Term(void);

s32 NetEth_Init(void);

s32 NetEth_SetAddress(s32 *addrMask);


/*
 * Starts the Ethernet link in link mode phyMode (gNetPhyMode) and sets
 * gNetIfState to NET_IF_CONNECTING. Returns AVE's result.
 */
// src: MH2 0x00308730
// src: MH1 0x00236440
s32 NetEth_Start(s32 phyMode) {
    s16 result = AveEth_Start(phyMode);

    gNetIfState = NET_IF_CONNECTING;
    return result;
}

s32 NetEth_IsLinkUp(void);

s32 NetEth_SetConnected(s32 unused0);


/*
 * Clears the interface's address (AveIf_ClearAddress), clears the
 * connected flag and sets gNetIfState to NET_IF_CLOSED. Returns 0.
 */
// src: MH2 0x003087D0
// src: MH1 0x002364E0
s32 NetEth_ClearAddress(s32 unused0) {
    AveIf_ClearAddress();
    gNetIfStarted[NET_STARTED_CONNECTED] = 0;
    gNetIfState = NET_IF_CLOSED;
    return 0;
}

s32 NetIf_GetOption8(void *buf);

s32 NetEth_Stop(void);

s32 NetEth_Term(void);


/*
 * Adds a route to dest through gateway (the LAN steps pass 0 and
 * gNetGateway) and marks the route set. Returns AVE's result, or -1 on
 * an error (the flag then stays as it was).
 */
// src: MH2 0x003088B0
// src: MH1 0x002365C0
s32 NetRoute_Add(s32 dest, s32 gateway) {
    s16 result = AveRoute_Add(dest, gateway);

    if (result < 0) {
        return -1;
    }
    gNetIfStarted[NET_STARTED_ROUTE] = 1;
    return result;
}


/*
 * Deletes the route to dest through gateway and clears the route flag.
 * Returns AVE's result, or -1 on an error (the flag then stays as it
 * was).
 */
// src: MH2 0x00308900
// src: MH1 0x00236610
s32 NetRoute_Delete(s32 dest, s32 gateway) {
    s16 result = AveRoute_Delete(dest, gateway);

    if (result < 0) {
        return -1;
    }
    gNetIfStarted[NET_STARTED_ROUTE] = 0;
    return result;
}

s32 NetDhcp_Init(void);


/* Stops AVE's DHCP client and clears its started flag. Returns 0. */
// src: MH2 0x00308970
// src: MH1 0x00236680
s32 NetDhcp_Term(void) {
    AveDhcp_Term();
    gNetIfStarted[NET_STARTED_DHCP] = 0;
    return 0;
}

s32 NetDhcp_Start(s32 addr, s32 dhcpParam);


/*
 * Returns AVE's DHCP state: negative on a failure, 3 once an address is
 * bound (seen: the LAN steps wait for 3).
 */
// src: MH2 0x003089D0
// src: MH1-SYM 0x002366E0
s32 NetDhcp_GetState(void) {
    return AveDhcp_GetState();
}

s32 NetDhcp_GetAddress(s32 *addrMask);

s32 NetDhcp_GetDns(char *domain, s32 *dnsServers);

s32 NetDhcp_GetRouter(s32 *out);

s32 NetDhcp_Release(s32 *addrMask, s32 dhcpParam);


/*
 * Checks for an interface event. A polled event is kept (gNetPendingEvent)
 * until NetIf_GetEvent takes it, and returned again meanwhile.
 * Returns 1 with the event in *out, 0 when there is none, or AVE's other
 * result.
 */
// src: MH2 0x00308AC0
// src: MH1 0x002367D0
s32 NetIf_PollEvent(s32 *out) {
    s32 result;

    if (gNetEventPending != 0) {
        *out = gNetPendingEvent;
        return 1;
    }
    result = AveIf_PollEvent(out);
    if (result != 0) {
        gNetEventPending = 1;
        gNetPendingEvent = *out;
    }
    return result;
}


/*
 * Drops the kept event and reads the event's details from AVE
 * (AveIf_GetEvent): its first word into *event; the other two words
 * are dropped. query is passed to AVE (seen: 0). Returns AVE's result
 * (positive when an event was read).
 */
// src: MH2 0x00308B30
// src: MH1 0x00236840
s32 NetIf_GetEvent(s32 query, s32 *event) {
    s32 eventArgA;
    s32 eventArgB;

    gNetEventPending = 0;
    gNetPendingEvent = 0;
    return AveIf_GetEvent(query, event, &eventArgA, &eventArgB);
}

s32 NetIf_AckEvent(s32 event);


/* Takes the socket layer's lock (gNetSockSema). */
// src: MH2 0x00308BA0
// src: MH1-SYM 0x002368C0
void NetSock_Lock(void) {
    WaitSema(gNetSockSema);
}


/* Releases the socket layer's lock (gNetSockSema). */
// src: MH2 0x00308BB0
// src: MH1-SYM 0x002368D0
void NetSock_Unlock(void) {
    SignalSema(gNetSockSema);
}

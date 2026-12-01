/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/ave_wrap.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define AveTcp_Send Ave_TcpSend
#define AveDhcp_GetState Ave_DhcpTimer
#define AveDhcp_Init Ave_DhcpInit
#define AveDhcp_Release Ave_DhcpReleaseNb
#define AveDhcp_Term Ave_DhcpDisp
#define AveDns_Free Ave_DnsReleaseTicket
#define AveDns_LookUp Ave_DnsLookUp
#define AveDns_Request Ave_DnsGetTicket
#define AveDns_Term Ave_DnsDisp
#define AveEth_Init Ave_NdgInit
#define AveEth_IsLinkUp Ave_NdgPolling
#define AveEth_Start Ave_NdgStart
#define AveEth_Stop Ave_NdgFinish
#define AveEth_Term Ave_NdgDisp
#define AveIf_AckEvent Ave_DgSelectDevice
#define AveIf_ClearAddress Ave_Ifdown
#define AveIf_Down Ave_TcpTerminate
#define AveIf_GetEvent Ave_DgGetDeviceInfo
#define AveIf_SetAddress Ave_Ifconfig
#define AveIf_Up Ave_TcpInitialize
#define AvePpp_Connect Ave_PppStart
#define AvePpp_Disconnect Ave_PppFinish
#define AvePpp_Init Ave_PppInit
#define AvePpp_SetOption Ave_PppSetOption
#define AvePpp_Term Ave_PppDisp
#define AveRoute_Add Ave_RouteAdd
#define AveRoute_Delete Ave_RouteDel
#define AveTcp_Abort Ave_TcpAbort
#define AveTcp_Delete Ave_TcpDelete
#define AveTcp_Open Ave_TcpOpen
#define AveTcp_SetOption Ave_SetOpt
#define AveWrap_Call Ave_SifCallRpc
#define AveWrap_IsIdle Ave_SifCallRpcEnd
#define AveWrap_Lock Ave_SifCallRpcSemaWait
#define AveWrap_Unbind Ave_SifUnBindRpc
#define AveWrap_Unlock Ave_SifCallRpcSemaSignal
#define gAveWrapBuf SifRpcWork
#define gAveWrapClient Ave_wrap_sif

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/ave.h"
#include "mh2/libkernl.h"

extern s32 gAveWrapSema;
extern s16 gAveWrapUnused;
extern s16 gAveWrapNoWait;
extern SifClientData gAveWrapClient;
extern AveWrapBuf gAveWrapBuf;

#define ALIGN16(x) (((x) % 16 != 0) ? (16 - (x) % 16) + (x) : (x))

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *dst, void *src, u32 n);
char *strcpy(char *dst, char *src);
char *strncpy(char *dst, char *src, u32 n);

s32 AveWrap_Bind(void);


/* Forgets the RPC binding by clearing gAveWrapClient. Returns 0. */
// src: MH2 0x00305F30
// src: MH1 0x00233BE0
s32 AveWrap_Unbind(void) {
    memset(&gAveWrapClient, 0, sizeof(SifClientData));
    return 0;
}

s16 AveWrap_Call(s32 funcNo, s32 sendSize, s32 recvSize);

s16 AveWrap_CallAsync(s32 funcNo, s32 sendSize, s32 recvSize);


/* Returns 1 when no call to the wrapper is in progress, 0 while one is. */
// src: MH2 0x00306160
// src: MH1 0x00233DA0
s32 AveWrap_IsIdle(void) {
    return (s16)!sceSifCheckStatRpc(&gAveWrapClient);
}

void AveWrap_Lock(void);

void AveWrap_Unlock(void);


/*
 * Brings the network interface up: sends ifFlag and ifKind in the first
 * two argument words of the buffer (AVE_FN_IF_UP). NetIf_Up picks the
 * pair from the device type and driver (seen: ifFlag is 1 only for the
 * AN986 and LANEGG Ethernet drivers). Returns the wrapper result.
 */
// src: MH2 0x003061B0
// src: MH1 0x00233DF0
s16 AveIf_Up(s32 ifFlag, s32 ifKind) {
    s16 callResult;

    AveWrap_Lock();
    gAveWrapBuf.arg[0] = ifFlag;
    gAveWrapBuf.arg[1] = ifKind;
    callResult = AveWrap_Call(AVE_FN_IF_UP, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Takes the network interface down (AVE_FN_IF_DOWN). Returns the
 * wrapper result.
 */
// src: MH2 0x00306210
// src: MH1 0x00233E50
s16 AveIf_Down(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_IF_DOWN, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Gives the interface its address, netmask and broadcast address
 * (AVE_FN_IF_SET_ADDRESS). Returns the wrapper result.
 */
// src: MH2 0x00306250
// src: MH1 0x00233E90
s16 AveIf_SetAddress(s32 address, s32 netmask, s32 broadcast) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->ifAddr.address = address;
    payload->ifAddr.netmask = netmask;
    payload->ifAddr.broadcast = broadcast;
    callResult = AveWrap_Call(AVE_FN_IF_SET_ADDRESS, 44, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Removes the address of the interface (AVE_FN_IF_CLEAR_ADDRESS).
 * Returns the wrapper result.
 */
// src: MH2 0x003062C0
// src: MH1 0x00233F00
s16 AveIf_ClearAddress(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_IF_CLEAR_ADDRESS, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Sets option number option of TCP connection sock to the len bytes at
 * src (AVE_FN_TCP_SET_OPTION; at most 256 bytes fit). Returns the
 * wrapper result.
 */
// src: MH2 0x00306300
// src: MH1 0x00233F40
s16 AveTcp_SetOption(s16 sock, s16 option, s16 len, void *src) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->tcpOpt.sock = sock;
    payload->tcpOpt.option = option;
    payload->tcpOpt.len = len;
    memcpy(payload->tcpOpt.data, src, len);
    callResult = AveWrap_Call(AVE_FN_TCP_SET_OPTION, 294, 32);
    AveWrap_Unlock();
    return callResult;
}

s16 AveTcp_GetOption(s16 sock, s16 option, s16 len, void *dst);


/*
 * Opens a TCP connection to address addr, port port (AVE_FN_TCP_OPEN).
 * openArg is sent with them (seen: 0, or NetAddr.openArg). Returns the
 * wrapper result: the handle of the new connection, or negative on
 * error.
 */
// src: MH2 0x00306460
// src: MH1 0x002340A0
s16 AveTcp_Open(s32 addr, u16 port, u16 openArg) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->tcpOpen.addr = addr;
    payload->tcpOpen.port = port;
    payload->tcpOpen.openArg = openArg;
    callResult = AveWrap_Call(AVE_FN_TCP_OPEN, 40, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Aborts TCP connection sock (AVE_FN_TCP_ABORT). Returns the wrapper
 * result.
 */
// src: MH2 0x003064D0
// src: MH1 0x00234160
s16 AveTcp_Abort(s16 sock) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->tcpIo.sock = sock;
    callResult = AveWrap_Call(AVE_FN_TCP_ABORT, 34, 32);
    AveWrap_Unlock();
    return callResult;
}

s16 AveTcp_Status(s16 sock, u16 *state, u16 *sendSpace, u16 *recvLen);

s16 AveTcp_Send(s16 sock, u8 *data, s16 len);

s16 AveTcp_Recv(s16 sock, void *buf, s16 len);


/*
 * Frees the handle of TCP connection sock (AVE_FN_TCP_DELETE). Returns
 * the wrapper result.
 */
// src: MH2 0x00306850
// src: MH1 0x002344F0
s16 AveTcp_Delete(s16 sock) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->tcpIo.sock = sock;
    callResult = AveWrap_Call(AVE_FN_TCP_DELETE, 34, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Adds a route to dest through gateway (AVE_FN_ROUTE_ADD; seen: dest 0,
 * the default route). Returns the wrapper result.
 */
// src: MH2 0x003068A0
// src: MH1 0x00234540
s16 AveRoute_Add(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    callResult = AveWrap_Call(AVE_FN_ROUTE_ADD, 40, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Removes the route AveRoute_Add made (AVE_FN_ROUTE_DELETE). Returns
 * the wrapper result.
 */
// src: MH2 0x00306900
// src: MH1 0x002345A0
s16 AveRoute_Delete(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    callResult = AveWrap_Call(AVE_FN_ROUTE_DELETE, 40, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Starts the PPP layer of the wrapper (AVE_FN_PPP_INIT). Returns the
 * wrapper result.
 */
// src: MH2 0x00306960
// src: MH1 0x00234600
s16 AvePpp_Init(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_PPP_INIT, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Stops the PPP layer of the wrapper (AVE_FN_PPP_TERM). Returns the
 * wrapper result.
 */
// src: MH2 0x003069A0
// src: MH1 0x00234640
s16 AvePpp_Term(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_PPP_TERM, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Dials with the connection settings: phyMode, isPppoe and lineMode go
 * in the three argument words; the payload (AveConfigArgs) gets the two
 * modem chat scripts, the configuration text, the account name and key, the
 * auth text, the auth flag and the five modem options, copied from
 * settings (AVE_FN_PPP_CONNECT). Returns the wrapper result.
 */
// src: MH2 0x003069E0
// src: MH1 0x00234680
s16 AvePpp_Connect(AveConfig *settings) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    gAveWrapBuf.arg[0] = settings->phyMode;
    payload = &gAveWrapBuf.data;
    gAveWrapBuf.arg[1] = settings->isPppoe;
    gAveWrapBuf.arg[2] = settings->lineMode;
    memset(payload, 0, sizeof(AveConfigArgs));
    payload->pppConfig.unk0 = settings->unk0;
    strcpy(payload->pppConfig.chat0, settings->chat0);
    strcpy(payload->pppConfig.chat1, settings->chat1);
    strcpy(payload->pppConfig.confText, settings->confText);
    strcpy(payload->pppConfig.authName, settings->authName);
    strcpy(payload->pppConfig.authKey, settings->authKey);
    payload->pppConfig.authFlag = settings->authFlag;
    strcpy(payload->pppConfig.authText, settings->authText);
    payload->pppConfig.modemOpt[0] = settings->modemOpt[0];
    payload->pppConfig.modemOpt[1] = settings->modemOpt[1];
    payload->pppConfig.modemOpt[2] = settings->modemOpt[2];
    payload->pppConfig.modemOpt[3] = settings->modemOpt[3];
    payload->pppConfig.modemOpt[4] = settings->modemOpt[4];
    callResult = AveWrap_Call(AVE_FN_PPP_CONNECT, 814, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Hangs up the PPP connection (AVE_FN_PPP_DISCONNECT). Returns the
 * wrapper result.
 */
// src: MH2 0x00306AF0
// src: MH1 0x00234790
s16 AvePpp_Disconnect(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_PPP_DISCONNECT, 32, 32);
    AveWrap_Unlock();
    return callResult;
}

s16 AvePpp_GetStatus(AveInfo *out);

s16 AvePpp_GetLinkState(s32 *out);


/*
 * Sets PPP option number option to the len bytes at src
 * (AVE_FN_PPP_SET_OPTION; at most 256 bytes fit; seen: option 1 with
 * a 4-byte value). Returns the wrapper result.
 */
// src: MH2 0x00306C80
// src: MH1 0x00234920
s16 AvePpp_SetOption(s16 option, s16 len, void *src) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->pppOpt.option = option;
    payload->pppOpt.len = len;
    memcpy(payload->pppOpt.data, src, len);
    callResult = AveWrap_Call(AVE_FN_PPP_SET_OPTION, 292, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Starts the Ethernet layer of the wrapper (AVE_FN_ETH_INIT). Returns
 * the wrapper result.
 */
// src: MH2 0x00306D00
// src: MH1 0x002349A0
s16 AveEth_Init(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_ETH_INIT, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Stops the Ethernet layer of the wrapper (AVE_FN_ETH_TERM). Returns
 * the wrapper result.
 */
// src: MH2 0x00306D40
// src: MH1 0x002349E0
s16 AveEth_Term(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_ETH_TERM, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Starts the Ethernet link in mode phyMode (gNetPhyMode, sent in the
 * first argument word; AVE_FN_ETH_START). Returns the wrapper result.
 */
// src: MH2 0x00306D80
// src: MH1 0x00234A20
s16 AveEth_Start(s16 phyMode) {
    s16 callResult;

    AveWrap_Lock();
    gAveWrapBuf.arg[0] = phyMode;
    callResult = AveWrap_Call(AVE_FN_ETH_START, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Asks whether the Ethernet link is up (AVE_FN_ETH_IS_LINK_UP). Returns
 * the wrapper result: nonzero once the link is up (seen: the connect
 * steps wait for nonzero).
 */
// src: MH2 0x00306DE0
// src: MH1 0x00234A80
s16 AveEth_IsLinkUp(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_ETH_IS_LINK_UP, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/* Stops the Ethernet link (AVE_FN_ETH_STOP). Returns the wrapper result. */
// src: MH2 0x00306E20
// src: MH1 0x00234AC0
s16 AveEth_Stop(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_ETH_STOP, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Starts the DHCP client of the wrapper (AVE_FN_DHCP_INIT). Returns the
 * wrapper result.
 */
// src: MH2 0x00306E60
// src: MH1 0x00234B00
s16 AveDhcp_Init(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_DHCP_INIT, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Stops the DHCP client of the wrapper (AVE_FN_DHCP_TERM). Returns the
 * wrapper result.
 */
// src: MH2 0x00306EA0
// src: MH1 0x00234B40
s16 AveDhcp_Term(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_DHCP_TERM, 32, 32);
    AveWrap_Unlock();
    return callResult;
}

s16 AveDhcp_GetDns(char *domain, s32 *primaryDns, s32 *secondaryDns);

s16 AveDhcp_GetRouter(s32 *out);

s16 AveDhcp_Start(s32 address, s32 dhcpArg);

s16 AveDhcp_GetAddress(s32 *address, s32 *netmask, s32 *broadcast);


/*
 * Returns the state of the DHCP client (AVE_FN_DHCP_GET_STATE); seen:
 * the connect steps take 3 as address obtained and negative as failed.
 */
// src: MH2 0x00307110
// src: MH1 0x00234DB0
s16 AveDhcp_GetState(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_DHCP_GET_STATE, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Gives the leased address back (AVE_FN_DHCP_RELEASE); dhcpArg is sent
 * as given (seen: 5). Returns the wrapper result.
 */
// src: MH2 0x00307150
// src: MH1 0x00234DF0
s16 AveDhcp_Release(s32 address, s32 dhcpArg) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->dhcp.address = address;
    payload->dhcp.dhcpArg = dhcpArg;
    callResult = AveWrap_Call(AVE_FN_DHCP_RELEASE, 40, 32);
    AveWrap_Unlock();
    return callResult;
}

s16 AveDns_Init(char *domain, s32 primaryDns, s32 secondaryDns);


/* Stops the resolver (AVE_FN_DNS_TERM). Returns the wrapper result. */
// src: MH2 0x00307250
// src: MH1 0x00234EF0
s16 AveDns_Term(void) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_DNS_TERM, 32, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Starts looking up host name name (copied with at most 511
 * characters and always terminated; AVE_FN_DNS_REQUEST). Returns the
 * wrapper result: the id of the request for AveDns_LookUp and
 * AveDns_Free, or negative on error.
 */
// src: MH2 0x00307290
// src: MH1 0x00234F30
s16 AveDns_Request(char *name) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    strncpy(payload->dnsName, name, sizeof(payload->dnsName));
    payload->dnsName[sizeof(payload->dnsName) - 1] = 0;
    callResult = AveWrap_Call(AVE_FN_DNS_REQUEST, 544, 32);
    AveWrap_Unlock();
    return callResult;
}


/* Frees DNS request id (AVE_FN_DNS_FREE). Returns the wrapper result. */
// src: MH2 0x003072F0
// src: MH1 0x00234F90
s16 AveDns_Free(s16 id) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->dnsLookUp.id = id;
    callResult = AveWrap_Call(AVE_FN_DNS_FREE, 34, 32);
    AveWrap_Unlock();
    return callResult;
}


/*
 * Asks for the answer to DNS request id (AVE_FN_DNS_LOOKUP); when the
 * result is not negative stores the address found in *addr. Returns the
 * wrapper result (seen: NetDns_LookUp tells -6 and -2 apart from other
 * errors).
 */
// src: MH2 0x00307340
// src: MH1 0x00234FE0
s16 AveDns_LookUp(s16 id, s32 *addr) {
    s16 callResult;
    AvePayload *payload;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->dnsLookUp.id = id;
    callResult = AveWrap_Call(AVE_FN_DNS_LOOKUP, 40, 40);
    if (0 <= callResult) {
        *addr = payload->dnsLookUp.addr;
    }
    AveWrap_Unlock();
    return callResult;
}

s16 AveIf_PollEvent(s32 *out);


/*
 * Reads the waiting interface event (AVE_FN_IF_GET_EVENT): sends
 * selector (seen: 0) and stores the first three words of the reply in
 * *status, *eventArgA and *eventArgB, whatever the result. Returns the wrapper
 * result (seen: positive when an event was read).
 */
// src: MH2 0x00307430
// src: MH1 0x002350D0
s16 AveIf_GetEvent(s32 selector, s32 *status, s32 *eventArgA, s32 *eventArgB) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    gAveWrapBuf.arg[0] = selector;
    callResult = AveWrap_Call(AVE_FN_IF_GET_EVENT, 32, 812);
    payload = &gAveWrapBuf.data;
    *status = payload->ifEvent.status;
    *eventArgA = payload->ifEvent.eventArgA;
    *eventArgB = payload->ifEvent.eventArgB;
    AveWrap_Unlock();
    return callResult;
}


/*
 * Acknowledges the event AveIf_GetEvent read, sending its status
 * back (AVE_FN_IF_ACK_EVENT). Returns the wrapper result (seen: 0 on
 * success).
 */
// src: MH2 0x003074C0
// src: MH1 0x00235160
s16 AveIf_AckEvent(s32 status) {
    s16 callResult;

    AveWrap_Lock();
    gAveWrapBuf.arg[0] = status;
    callResult = AveWrap_Call(AVE_FN_IF_ACK_EVENT, 32, 32);
    AveWrap_Unlock();
    return callResult;
}

s16 AveIf_GetOption(s32 option, s32 len, void *dst);

extern s32 gAveWrapSema;

/* BOTH GAMES | online > connection > ave_wrap.c */
/* The game's side of AVE, the network module (Capcom's wrapper round ACCESS's AVE-TCP library) on the IOP (the
   PlayStation 2's second processor, which runs the network adapter and modem). Each function here asks the module to do
   one thing (bring the network up, open a connection, dial, ask the network for an address, look a name up) by a remote
   call (RPC: a request sent across to the IOP, which runs it and sends back its answer, the module's answer each
   function returns). The AVE_FN_ numbers say which job. TCP is the internet's way of sending data; PPP the dial-up
   login; NDG the Ethernet link; DHCP the network giving the console an address; DNS the look-up that turns a name into
   an address.

   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/ave_wrap.c. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/libkernl_2.h"
#include "collection_f2.h"
#include "open_source_newlib_decls.h"
#include "ave_wrap_decls.h"



char *strcpy(char *dst, char *src);

/* Forgets the link to AVE (the record Ave_SifBindRpc filled in so that requests can reach the network program on the
   second processor) by clearing it. Returns 0. CpInetTerminate calls it when the game shuts its network code down.
   Name: from Monster Hunter 1's decomp (mh1-xbox). */
// src: MH2 0x00305F30
// src: MH1 0x00233BE0
s32 Ave_SifUnBindRpc(void) {
    memset(&Ave_wrap_sif, 0, sizeof(SifClientData));
    return 0;
}

/* Returns 1 when no request to AVE (the network program on the second processor) is in progress, 0 while one is.
   Ave_SifCallRpcNb and CpInetTcpNbCallEnd ask it while they wait for a request that does not wait for its answer.
   Name: from Monster Hunter 1's decomp (mh1-xbox). */
// src: MH2 0x00306160
// src: MH1 0x00233DA0
s32 Ave_SifCallRpcEnd(void) {
    return (s16)!sceSifCheckStatRpc(&Ave_wrap_sif);
}

#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
/* The USA builds have an earlier form of this wrapper (see AVE_US_CALL in ave.h): what is sent and what comes
   back are two buffers, every function reads the result from the reply itself, and none stops at an error before
   copying the reply out. Ave_SetOpt and Ave_GetOpt are not in those builds; Ave_TcpOpen is with the rest of the
   library's TCP calls in regional/network. */

/* Ave_TcpInitialize: AVE TCP network module, TCP initialize.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_TcpInitialize(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_TCP_INITIALIZE, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_TcpTerminate: AVE TCP network module, TCP terminate.
   Takes the network interface down (AVE_FN_TCP_TERMINATE). Returns the wrapper result. This is the USA
   form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_TcpTerminate(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_TCP_TERMINATE, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Gives the interface its address, netmask and broadcast address (AVE_FN_IFCONFIG). Returns the wrapper result.
   This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_Ifconfig(s32 address, s32 netmask, s32 broadcast) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->ifAddr.address = address;
    payload->ifAddr.netmask = netmask;
    payload->ifAddr.broadcast = broadcast;
    AVE_US_CALL(AVE_FN_IFCONFIG, 44, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Removes the address of the interface (AVE_FN_IFDOWN). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_Ifdown(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_IFDOWN, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_TcpAbort: AVE TCP network module, TCP abort.
   Aborts TCP connection sock (AVE_FN_TCP_ABORT). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_TcpAbort(s16 sock) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.tcpIo.sock = sock;
    AVE_US_CALL(AVE_FN_TCP_ABORT, 34, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_TcpDelete: AVE TCP network module, TCP delete.
   Frees the handle of TCP connection sock (AVE_FN_TCP_DELETE). Returns the wrapper result. This is the USA
   form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_TcpDelete(s16 sock) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.tcpIo.sock = sock;
    AVE_US_CALL(AVE_FN_TCP_DELETE, 34, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_RouteAdd: AVE TCP network module, route add.
   Adds a route to dest through gateway (AVE_FN_ROUTE_ADD; seen: dest 0, the default route). Returns the wrapper
   result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_RouteAdd(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    AVE_US_CALL(AVE_FN_ROUTE_ADD, 40, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Removes the route Ave_RouteAdd made (AVE_FN_ROUTE_DEL). Returns the wrapper result. This is the USA
   form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_RouteDel(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    AVE_US_CALL(AVE_FN_ROUTE_DEL, 40, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppInit: AVE TCP network module, dial-up connection (PPP) set up.
   Starts the PPP layer of the wrapper (AVE_FN_PPP_INIT). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_PppInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_PPP_INIT, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppDisp: Ave_ stands for the AVE TCP network module, Ppp for the dial-up connection (PPP) and Disp for "dispose"
   (shut down), not draw. Stops the PPP layer of the wrapper (AVE_FN_PPP_DISP). Returns the wrapper result. This is the
   USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_PppDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_PPP_DISP, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppStart: AVE TCP network module, dial-up connection (PPP) start.
   Starts the dial-up connection. Here the caller passes each setting by itself: the two flags, the five texts
   (0x100 bytes each in what is sent) and the three argument words.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_PppStart(s16 alwaysOne, s16 dialType, char *dialNumber, char *authName, char *authKey, char *outsideLine,
                 char *chat0, s16 isPppoe, s32 phyMode, s16 lineMode) {
    AveUsConfigArgs *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.arg[0] = isPppoe;
    SifRpcSend.arg[1] = phyMode;
    SifRpcSend.arg[2] = lineMode;
    payload = (AveUsConfigArgs *)&SifRpcSend.data;
    payload->alwaysOne = alwaysOne;
    payload->dialType = dialType;
    strcpy(payload->text[0], dialNumber);
    strcpy(payload->text[1], authName);
    strcpy(payload->text[2], authKey);
    strcpy(payload->text[3], outsideLine);
    strcpy(payload->text[4], chat0);
    AVE_US_CALL(AVE_FN_PPP_START, 1316, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppFinish: AVE TCP network module, dial-up connection (PPP) finish.
   Hangs up the PPP connection (AVE_FN_PPP_FINISH). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_PppFinish(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_PPP_FINISH, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppSetOption: AVE TCP network module, dial-up connection (PPP) set option.
   Sets PPP option number option to the len bytes at src (AVE_FN_PPP_SET_OPTION; at most 256 bytes fit; seen:
   option 1 with a 4-byte value). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_PppSetOption(s16 option, s16 len, void *src) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->pppOpt.option = option;
    payload->pppOpt.len = len;
    memcpy(payload->pppOpt.data, src, len);
    AVE_US_CALL(AVE_FN_PPP_SET_OPTION, 292, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgInit: AVE TCP network module, Ethernet (NDG) set up.
   Starts the Ethernet layer of the wrapper (AVE_FN_NDG_INIT). Returns the wrapper result. This is the USA
   form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_NdgInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_NDG_INIT, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgDisp: Ave_ stands for the AVE TCP network module, Ndg for the cable (Ethernet) connection and Disp for
   "dispose" (shut down), not draw. Stops the Ethernet layer of the wrapper (AVE_FN_NDG_DISP). Returns the wrapper
   result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_NdgDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_NDG_DISP, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgStart: AVE TCP network module, Ethernet (NDG) start.
   Starts the Ethernet link in mode phyMode (sent in the first argument word; AVE_FN_NDG_START). Returns the
   wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_NdgStart(s32 phyMode) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.arg[0] = phyMode;
    AVE_US_CALL(AVE_FN_NDG_START, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgPolling: AVE TCP network module, Ethernet (NDG) polling.
   Asks whether the Ethernet link is up (AVE_FN_NDG_POLLING). Returns the wrapper result: nonzero once the link is
   up (seen: the connect steps wait for nonzero). This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_NdgPolling(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_NDG_POLLING, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgFinish: AVE TCP network module, Ethernet (NDG) finish.
   Stops the Ethernet link (AVE_FN_NDG_FINISH). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_NdgFinish(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_NDG_FINISH, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpInit: AVE TCP network module, automatic network address (DHCP) set up.
   Starts the DHCP client of the wrapper (AVE_FN_DHCP_INIT). Returns the wrapper result. This is the USA
   form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DhcpInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_INIT, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpDisp: Ave_ stands for the AVE TCP network module, Dhcp for the automatic network address (DHCP) and Disp for
   "dispose" (shut down), not draw. Stops the DHCP client of the wrapper (AVE_FN_DHCP_DISP). Returns the wrapper result.
   This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DhcpDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_DISP, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpTimer: AVE TCP network module, automatic network address (DHCP) timer.
   Returns the state of the DHCP client (AVE_FN_DHCP_TIMER); seen: the connect steps take 3 as address obtained
   and negative as failed. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DhcpTimer(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_TIMER, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Gives the leased address back (AVE_FN_DHCP_RELEASE_NB); dhcpArg is sent as given (seen: 5). Returns the wrapper
   result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DhcpReleaseNb(s32 address, s32 dhcpArg) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->dhcp.address = address;
    payload->dhcp.dhcpArg = dhcpArg;
    AVE_US_CALL(AVE_FN_DHCP_RELEASE_NB, 40, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsDisp: Ave_ stands for the AVE TCP network module, Dns for the name look-up and Disp for "dispose" (shut down),
   not draw. Stops the resolver (AVE_FN_DNS_DISP). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DnsDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DNS_DISP, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsGetTicket: AVE TCP network module, DNS get ticket.
   Starts looking up host name name (copied with at most 511 characters and always terminated;
   AVE_FN_DNS_GET_TICKET). Returns the wrapper result: the id of the request for Ave_DnsLookUp and
   Ave_DnsReleaseTicket, or negative on error. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DnsGetTicket(char *name) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    strncpy(payload->dnsName, name, 0x200);
    payload->dnsName[0x1FF] = 0;
    AVE_US_CALL(AVE_FN_DNS_GET_TICKET, 544, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsReleaseTicket: AVE TCP network module, DNS release ticket.
   Frees DNS request id (AVE_FN_DNS_RELEASE_TICKET). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DnsReleaseTicket(s16 id) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.dnsLookUp.id = id;
    AVE_US_CALL(AVE_FN_DNS_RELEASE_TICKET, 34, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsLookUp: AVE TCP network module, DNS look up.
   Asks for the answer to DNS request id (AVE_FN_DNS_LOOK_UP) and stores the reply's address in *addr, whatever the
   result. Returns the wrapper result (seen: CpInetDnsLookUp tells -6 and -2 apart from other errors).
   This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DnsLookUp(s16 id, s32 *addr) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.data.dnsLookUp.id = id;
    AVE_US_CALL(AVE_FN_DNS_LOOK_UP, 40, 40);
    *addr = SifRpcRecv.data.dnsLookUp.addr;
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Copies the records of the network devices to dst: the result is their count, and each record is 0x30C bytes.
   Returns -1 when count is over 4 or the call fails.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DgGetDeviceInfo(void *dst, s32 count) {
    AvePayload *payload;
    s32 n;

    Ave_SifCallRpcSemaWait();
    if (count > 4) {
        return -1;
    }
    SifRpcSend.data.devInfo.deviceId = count;
    AVE_US_CALL(AVE_FN_DG_GET_DEVICE_INFO, 3156, 3156);
    n = SifRpcRecv.result.len;
    payload = &SifRpcRecv.data;
    if (n < 0) {
        return -1;
    }
    memcpy(dst, &payload->raw[4], n * 0x30C);
    Ave_SifCallRpcSemaSignal();
    return n;
}

/* Tells the AVE module to use the device with this id, the one Ave_DgGetDeviceInfo read
   (AVE_FN_DG_SELECT_DEVICE). Returns the wrapper result, 0 on success. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DgSelectDevice(s32 deviceId) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcSend.arg[0] = deviceId;
    AVE_US_CALL(AVE_FN_DG_SELECT_DEVICE, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}
#else

/* Starts AVE's internet part on the console's network connection (the network interface: the adapter, cable or
   modem, as the console's network code sees it). It sends ifFlag and ifKind as the request's first two numbers
   (AVE_FN_TCP_INITIALIZE). CpInetTcpInitialize picks the pair from the kind of adapter and its driver (the program
   that runs it); ifFlag is 1 only for the two Ethernet adapters' drivers, AN986 and LANEGG. Returns AVE's answer.
   It runs during the steps that connect the console to the network.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003061B0
// src: MH1 0x00233DF0
s16 Ave_TcpInitialize(s32 ifFlag, s32 ifKind) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = ifFlag;
    SifRpcWork.arg[1] = ifKind;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_INITIALIZE, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Stops AVE's internet part on the network connection (AVE_FN_TCP_TERMINATE). Returns AVE's answer.
   CpInetTcpTerminate calls it when the game leaves the network.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306210
// src: MH1 0x00233E50
s16 Ave_TcpTerminate(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_TCP_TERMINATE, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Gives the network connection its address (the console's number on the network), its netmask (which part of the
   address names the local network) and its broadcast address (the address that reaches every machine on that
   network) (AVE_FN_IFCONFIG). The request carries 44 bytes and asks for 32 back. Returns AVE's answer.
   CpInetNdgSetConfig calls it when a cable connection is set up by hand.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306250
// src: MH1 0x00233E90
s16 Ave_Ifconfig(s32 address, s32 netmask, s32 broadcast) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->ifAddr.address = address;
    payload->ifAddr.netmask = netmask;
    payload->ifAddr.broadcast = broadcast;
    callResult = Ave_SifCallRpc(AVE_FN_IFCONFIG, 44, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Removes the network connection's address (AVE_FN_IFDOWN). Returns AVE's answer. CpInetNdgIfDown calls it when a
   cable connection is taken down.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003062C0
// src: MH1 0x00233F00
s16 Ave_Ifdown(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_IFDOWN, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Changes one setting (option number `option`) of internet connection sock to the len bytes at src (AVE_FN_SET_OPT;
   at most 256 bytes fit, so the request carries 294 bytes: 38 of header and 256 of value). Returns AVE's answer.
   CpInetTcpSetOption calls it as the game opens its connection to the game server.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306300
// src: MH1 0x00233F40
s16 Ave_SetOpt(s16 sock, s16 option, s16 len, void *src) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpOpt.sock = sock;
    payload->tcpOpt.option = option;
    payload->tcpOpt.len = len;
    memcpy(payload->tcpOpt.data, src, len);
    callResult = Ave_SifCallRpc(AVE_FN_SET_OPT, 294, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Opens an internet connection (TCP: the internet's way of sending data that arrives whole and in order) to address
   addr, port port (the number that picks which service on that machine) (AVE_FN_TCP_OPEN). openArg is sent with them
   (seen: 0, or NetAddr.openArg). Returns AVE's answer: the new connection's number (its handle, used to name it
   later), or below 0 on error. The game calls it when it connects to the lobby or game server.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306460
// src: MH1 0x002340A0
s16 Ave_TcpOpen(s32 addr, u16 port, u16 openArg) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpOpen.addr = addr;
    payload->tcpOpen.port = port;
    payload->tcpOpen.openArg = openArg;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_OPEN, 40, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Cuts internet connection sock off at once (AVE_FN_TCP_ABORT), without the polite close that Ave_TcpClose makes
   (which lets the other side finish first). Returns AVE's answer. The game calls it when a connection is lost or
   given up.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003064D0
// src: MH1 0x00234160
s16 Ave_TcpAbort(s16 sock) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpIo.sock = sock;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_ABORT, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Frees connection number sock (its handle) once the connection is closed, so AVE can use the number again
   (AVE_FN_TCP_DELETE). Returns AVE's answer. The game calls it after closing or cutting off a connection.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306850
// src: MH1 0x002344F0
s16 Ave_TcpDelete(s16 sock) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpIo.sock = sock;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_DELETE, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_RouteAdd: Ave_ stands for AVE, the network program.
   Adds a route: tells AVE to send traffic for dest through gateway, the machine (usually the home router) that passes
   it on to the internet (AVE_FN_ROUTE_ADD; seen: dest 0, every address not on the local network). Returns AVE's
   answer. CpInetRouteAdd calls it during the steps that connect the console to the network.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003068A0
// src: MH1 0x00234540
s16 Ave_RouteAdd(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    callResult = Ave_SifCallRpc(AVE_FN_ROUTE_ADD, 40, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Removes the route Ave_RouteAdd made (the way out to the internet through gateway) (AVE_FN_ROUTE_DEL). Returns
   AVE's answer. CpInetRouteDel calls it when the game leaves the network.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306900
// src: MH1 0x002345A0
s16 Ave_RouteDel(s32 dest, s32 gateway) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->route.dest = dest;
    payload->route.gateway = gateway;
    callResult = Ave_SifCallRpc(AVE_FN_ROUTE_DEL, 40, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppInit: Ave_ stands for AVE, the network program; Ppp for the dial-up login (PPP).
   Starts AVE's dial-up part (AVE_FN_PPP_INIT). Returns AVE's answer. CpInetPppInitialize calls it during the
   dial-up connect steps.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306960
// src: MH1 0x00234600
s16 Ave_PppInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_PPP_INIT, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppDisp: Ave_ stands for the AVE TCP network module, Ppp for the dial-up connection (PPP) and Disp for "dispose"
   (shut down), not draw: it stops AVE's dial-up part (AVE_FN_PPP_DISP). Returns AVE's answer. CpInetPppCleanup calls it
   when the game disconnects.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003069A0
// src: MH1 0x00234640
s16 Ave_PppDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_PPP_DISP, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppStart: Ave_ stands for AVE, the network program; Ppp for the dial-up login (PPP). Dials and logs in with the
   player's connection settings: the line kind (phyMode), whether it is a broadband login (isPppoe) and lineMode go as
   the request's three numbers; the request's data (AveConfigArgs) gets the two modem scripts (what to send the modem
   and what to wait for), the phone number, the account name and password (key), the outside line text, the dial type
   and the five modem options, copied from settings; unk0 is copied too, its use not known yet (AVE_FN_PPP_START). The
   request carries 814 bytes. Returns AVE's answer. CpInetPppStart calls it during the dial-up connect steps.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003069E0
// src: MH1 0x00234680
s16 Ave_PppStart(AveConfig *settings) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = settings->phyMode;
    payload = &SifRpcWork.data;
    SifRpcWork.arg[1] = settings->isPppoe;
    SifRpcWork.arg[2] = settings->lineMode;
    memset(payload, 0, sizeof(AveConfigArgs));
    payload->pppConfig.unk0 = settings->unk0;
    strcpy(payload->pppConfig.chat0, settings->chat0);
    strcpy(payload->pppConfig.chat1, settings->chat1);
    strcpy(payload->pppConfig.dialNumber, settings->dialNumber);
    strcpy(payload->pppConfig.authName, settings->authName);
    strcpy(payload->pppConfig.authKey, settings->authKey);
    payload->pppConfig.dialType = settings->dialType;
    strcpy(payload->pppConfig.outsideLine, settings->outsideLine);
    payload->pppConfig.modemOpt[0] = settings->modemOpt[0];
    payload->pppConfig.modemOpt[1] = settings->modemOpt[1];
    payload->pppConfig.modemOpt[2] = settings->modemOpt[2];
    payload->pppConfig.modemOpt[3] = settings->modemOpt[3];
    payload->pppConfig.modemOpt[4] = settings->modemOpt[4];
    callResult = Ave_SifCallRpc(AVE_FN_PPP_START, 814, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppFinish: Ave_ stands for AVE, the network program; Ppp for the dial-up login (PPP).
   Hangs up the dial-up connection (AVE_FN_PPP_FINISH). Returns AVE's answer. CpInetPppFinish calls it when the game
   disconnects.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306AF0
// src: MH1 0x00234790
s16 Ave_PppFinish(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_PPP_FINISH, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppSetOption: Ave_ stands for AVE, the network program; Ppp for the dial-up login (PPP).
   Changes one setting (option number `option`) of the dial-up login to the len bytes at src (AVE_FN_PPP_SET_OPTION; at
   most 256 bytes fit; seen: option 1 with a 4-byte value). Returns AVE's answer. CpInetPppSetOption calls it during
   the dial-up connect steps.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306C80
// src: MH1 0x00234920
s16 Ave_PppSetOption(s16 option, s16 len, void *src) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->pppOpt.option = option;
    payload->pppOpt.len = len;
    memcpy(payload->pppOpt.data, src, len);
    callResult = Ave_SifCallRpc(AVE_FN_PPP_SET_OPTION, 292, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgInit: Ave_ stands for AVE, the network program; Ndg for the cable (Ethernet) connection.
   Starts AVE's cable part (AVE_FN_NDG_INIT). Returns AVE's answer. CpInetNdgInitialize calls it during the cable
   connect steps.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306D00
// src: MH1 0x002349A0
s16 Ave_NdgInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_NDG_INIT, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgDisp: Ave_ stands for the AVE TCP network module, Ndg for the cable (Ethernet) connection and Disp for
   "dispose" (shut down), not draw: it stops AVE's cable part (AVE_FN_NDG_DISP). Returns AVE's answer. CpInetNdgCleanup
   calls it when the game disconnects.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306D40
// src: MH1 0x002349E0
s16 Ave_NdgDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_NDG_DISP, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgStart: Ave_ stands for AVE, the network program; Ndg for the cable (Ethernet) connection.
   Starts the cable link in line mode phyMode (its speed and kind, sent as the request's first number;
   AVE_FN_NDG_START). Returns AVE's answer. CpInetNdgStart calls it during the cable connect steps.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306D80
// src: MH1 0x00234A20
s16 Ave_NdgStart(s16 phyMode) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = phyMode;
    callResult = Ave_SifCallRpc(AVE_FN_NDG_START, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgPolling: Ave_ stands for AVE, the network program; Ndg for the cable (Ethernet) connection.
   Asks whether the cable link is working yet (AVE_FN_NDG_POLLING). Returns AVE's answer: not 0 once it is.
   CpInetNdgPolling calls it each frame while the cable connect steps wait for the link.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306DE0
// src: MH1 0x00234A80
s16 Ave_NdgPolling(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_NDG_POLLING, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_NdgFinish: Ave_ stands for AVE, the network program; Ndg for the cable (Ethernet) connection.
   Stops the cable link (AVE_FN_NDG_FINISH). Returns AVE's answer. CpInetNdgFinish calls it when the game
   disconnects.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306E20
// src: MH1 0x00234AC0
s16 Ave_NdgFinish(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_NDG_FINISH, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpInit: Ave_ stands for AVE, the network program; Dhcp for getting an address from the network by itself
   (DHCP). Starts AVE's part that asks the network for an address (AVE_FN_DHCP_INIT). Returns AVE's answer.
   CpInetDhcpInitialize calls it during the cable connect steps.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306E60
// src: MH1 0x00234B00
s16 Ave_DhcpInit(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_INIT, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpDisp: Ave_ stands for the AVE TCP network module, Dhcp for the automatic network address (DHCP) and Disp for
   "dispose" (shut down), not draw: it stops AVE's part that asks for an address (AVE_FN_DHCP_DISP).
   Returns AVE's answer. CpInetDhcpDispose calls it when the game leaves the network.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306EA0
// src: MH1 0x00234B40
s16 Ave_DhcpDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_DISP, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpTimer: Ave_ stands for AVE, the network program; Dhcp for getting an address from the network (DHCP).
   Despite "Timer" in its name, it gives the state of the address request (AVE_FN_DHCP_TIMER): the connect steps take
   3 as "address obtained" and below 0 as failed. CpInetDhcpTimer calls it each frame while they wait.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307110
// src: MH1 0x00234DB0
s16 Ave_DhcpTimer(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_TIMER, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* When the PlayStation 2 goes online, the network lends it an address (its number on the network) for a while; the
   service that lends addresses is called DHCP. On leaving, the game hands the address back with this function, so that
   someone else can have it. The work is done by AVE, the network program that runs on the console's second processor:
   this function waits its turn to talk to AVE, passes it the address and dhcpArg (the callers seen pass 5; its use is
   not known), and asks for job AVE_FN_DHCP_RELEASE_NB. "Nb" is "non-blocking": the call does not wait for the network
   to finish. What comes out: the answer of the call to AVE, as the other Ave_ functions give it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307150
// src: MH1 0x00234DF0
s16 Ave_DhcpReleaseNb(s32 address, s32 dhcpArg) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->dhcp.address = address;
    payload->dhcp.dhcpArg = dhcpArg;
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_RELEASE_NB, 40, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsDisp: Ave_ stands for the AVE TCP network module and Disp for "dispose" (shut down), not draw. It stops the
   name look-up part (AVE_FN_DNS_DISP), the part that turns a server's name into its address.  Returns AVE's answer.
   CpInetDnsDispose calls it when the game leaves the network.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307250
// src: MH1 0x00234EF0
s16 Ave_DnsDisp(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DNS_DISP, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsGetTicket: Ave_ stands for AVE, the network program.
   Starts looking up the address of a server's name (at most 511 letters are copied, and an end mark always follows;
   AVE_FN_DNS_GET_TICKET). Returns AVE's answer: the request's number (its ticket) for Ave_DnsLookUp and
   Ave_DnsReleaseTicket, or below 0 on error. The game calls it when it connects to a server by name.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307290
// src: MH1 0x00234F30
s16 Ave_DnsGetTicket(char *name) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    strncpy(payload->dnsName, name, sizeof(payload->dnsName));
    payload->dnsName[sizeof(payload->dnsName) - 1] = 0;
    callResult = Ave_SifCallRpc(AVE_FN_DNS_GET_TICKET, 544, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsReleaseTicket: Ave_ stands for AVE, the network program.
   Frees name look-up request number id once its answer has been read (AVE_FN_DNS_RELEASE_TICKET). Returns AVE's
   answer.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003072F0
// src: MH1 0x00234F90
s16 Ave_DnsReleaseTicket(s16 id) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->dnsLookUp.id = id;
    callResult = Ave_SifCallRpc(AVE_FN_DNS_RELEASE_TICKET, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsLookUp: Ave_ stands for AVE, the network program.
   Asks for the answer to name look-up request number id (AVE_FN_DNS_LOOK_UP); when the result is 0 or more it stores
   the address found in the place addr points to. Returns AVE's answer (seen: CpInetDnsLookUp tells -6 and -2 apart
   from other errors). The game asks it while it waits for a server's address.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307340
// src: MH1 0x00234FE0
s16 Ave_DnsLookUp(s16 id, s32 *addr) {
    s16 callResult;
    AvePayload *payload;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->dnsLookUp.id = id;
    callResult = Ave_SifCallRpc(AVE_FN_DNS_LOOK_UP, 40, 40);
    if (0 <= callResult) {
        *addr = payload->dnsLookUp.addr;
    }
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Reads the record of one network adapter or modem plugged into the console (record number selector; the game
   always asks for 0) from AVE (AVE_FN_DG_GET_DEVICE_INFO), and stores its first three 4-byte numbers in the places
   deviceId, unk4 and unk8 point to, whatever the result. The game keeps the first (the device's id) in its device
   table and does not use the other two. The request asks for 812 bytes back. Returns AVE's answer, above 0 when a
   record was read. CpInetDevGetStatus calls it when the game checks what is plugged in.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307430
// src: MH1 0x002350D0
s16 Ave_DgGetDeviceInfo(s32 selector, s32 *deviceId, s32 *unk4, s32 *unk8) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = selector;
    callResult = Ave_SifCallRpc(AVE_FN_DG_GET_DEVICE_INFO, 32, 812);
    payload = &SifRpcWork.data;
    *deviceId = payload->devInfo.deviceId;
    *unk4 = payload->devInfo.unk4;
    *unk8 = payload->devInfo.unk8;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Tells AVE (the network program) to use the network adapter or modem with this id, the one Ave_DgGetDeviceInfo read
   (AVE_FN_DG_SELECT_DEVICE). Returns AVE's answer, 0 on success. CpInetDevSelect calls it before the game
   connects.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003074C0
// src: MH1 0x00235160
s16 Ave_DgSelectDevice(s32 deviceId) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.arg[0] = deviceId;
    callResult = Ave_SifCallRpc(AVE_FN_DG_SELECT_DEVICE, 32, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}
#endif

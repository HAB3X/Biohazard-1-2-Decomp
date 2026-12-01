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
#define AveDhcp_GetAddress Ave_DhcpGetIfInfo
#define AveDhcp_GetDns Ave_DhcpGetDns
#define AveDhcp_Release Ave_DhcpReleaseNb
#define AveIf_AckEvent Ave_DgSelectDevice
#define AveIf_GetOption Ave_DgGetOption
#define AveIf_SetAddress Ave_Ifconfig
#define AvePpp_GetLinkState Ave_PppGetUsbDeviceId
#define AvePpp_SetOption Ave_PppSetOption
#define AveTcp_Open Ave_TcpOpen
#define NetDhcp_GetAddress CpInetDhcpGetIfInfo
#define NetDhcp_GetDns CpInetDhcpGetDns
#define NetDhcp_Release CpInetDhcpReleaseNb
#define NetEth_SetAddress CpInetNdgSetConfig
#define NetIf_GetOption8 CpInetNdgGetStatus
#define NetPpp_GetLinkState CpInetPppGetUsbDeviceID
#define NetPpp_SetOption1 CpInetPppSetOption
#define NetTcp_Result common_error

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

s32 NetTcp_Init(void);

s32 NetTcp_Term(void);

s32 NetTcp_Result(s32 result);

s32 NetTcp_IsIdle(void);

s32 NetIf_IsConnected(void);

s32 NetIf_GetState(void);

s32 NetIf_SetErrorCheck(s32 enable);

s32 NetIf_PollError(s32 devType, s32 useDhcp);

s32 NetIf_GetError(void);

s16 NetIf_Up(s32 devType, s32 driver);

s16 NetIf_Down(void);


/*
 * Opens a TCP connection to dest's address and port (AveTcp_Open).
 * Returns the socket handle, or a negative AVE error.
 */
// src: MH2 0x00307950
// src: MH1-SYM 0x002355C0
s32 NetTcp_Open(NetAddr *dest) {
    return NetTcp_Result(AveTcp_Open(dest->addr, dest->port, dest->openArg));
}

s32 NetTcp_GetOptions(s32 sock, s32 *opts);

s32 NetTcp_SetOptions(s32 sock, s32 *opts);

s32 NetTcp_Status(s32 sock, NetTcpStatus *status);

s32 NetTcp_Recv(s32 sock, void *buf, s16 len);

s32 NetTcp_Send(s32 sock, void *data, s16 len);

s32 NetTcp_Abort(s32 sock);

s32 NetTcp_Delete(s32 *sock);

s32 NetDns_Init(char *domain, s32 primaryDns, s32 secondaryDns);

s32 NetDns_Term(void);

s32 NetDns_Request(char *name);

s32 NetDns_Free(s16 id);

s32 NetDns_LookUp(s16 id, s32 *addr);

s32 NetPpp_Init(void);


/*
 * Sets AVE PPP option 1 (4 bytes) from *src. The dial-up passes 10.
 * Returns AVE's result.
 */
// src: MH2 0x00307F10
// src: MH1 0x00235C20
s16 NetPpp_SetOption1(void *src) {
    return AvePpp_SetOption(1, sizeof(s32), src);
}

s32 NetPpp_GetInfo(s32 *out);

s32 NetModem_GetChat(s32 devType, s32 driver, s32 unused2, s32 unused3, char **chats);


/*
 * Returns the PPP link state word from AVE (AvePpp_GetLinkState) when
 * that call returns 1, else -1. The dial-up stores it in the device's
 * status and stops when it is negative.
 */
// src: MH2 0x003080F0
// src: MH1 0x00235E00
s32 NetPpp_GetLinkState(void) {
    s32 linkState;

    if (AvePpp_GetLinkState(&linkState) == 1) {
        return linkState;
    }
    return -1;
}

s32 NetPpp_Connect(NetDialArg *arg);

s32 NetPpp_SetConnected(s32 unused0);

s32 NetPpp_SetClosed(s32 unused0);

s32 NetPpp_GetStatus(NetConnInfo *out);

s32 NetPpp_Disconnect(s32 unused0);

s32 NetPpp_Term(void);

s32 NetEth_Init(void);


/*
 * Sets the interface's address and netmask from addrMask[0] and [1]
 * (AveIf_SetAddress). The third value passed, addr | ~(addr & netmask),
 * is always 0xFFFFFFFF; the game's code computes it this way. Returns 0,
 * or -1 when AVE fails.
 */
// src: MH2 0x003086F0
// src: MH1 0x00236400
s32 NetEth_SetAddress(s32 *addrMask) {
    s32 netmask = addrMask[1];
    s32 addr = addrMask[0];

    return -(AveIf_SetAddress(addr, netmask, addr | ~(addr & netmask)) < 0);
}

s32 NetEth_Start(s32 phyMode);

s32 NetEth_IsLinkUp(void);

s32 NetEth_SetConnected(s32 unused0);

s32 NetEth_ClearAddress(s32 unused0);


/*
 * Reads AVE interface option 8 (4 bytes) into buf. Returns 0 when
 * exactly 4 bytes came back, else -1.
 */
// src: MH2 0x00308810
// src: MH1 0x00236520
s32 NetIf_GetOption8(void *buf) {
    return -(AveIf_GetOption(8, sizeof(s32), buf) != 4);
}

s32 NetEth_Stop(void);

s32 NetEth_Term(void);

s32 NetRoute_Add(s32 dest, s32 gateway);

s32 NetRoute_Delete(s32 dest, s32 gateway);

s32 NetDhcp_Init(void);

s32 NetDhcp_Term(void);

s32 NetDhcp_Start(s32 addr, s32 dhcpParam);

s32 NetDhcp_GetState(void);


/*
 * Reads the address DHCP got into addrMask[0] and the netmask into
 * addrMask[1]; AVE's third word is dropped. Returns AVE's result.
 */
// src: MH2 0x00308A00
// src: MH1 0x00236710
s32 NetDhcp_GetAddress(s32 *addrMask) {
    s32 thirdWord;

    return AveDhcp_GetAddress(addrMask, addrMask + 1, &thirdWord);
}


/*
 * Reads the domain name DHCP gave into domain and the two DNS servers
 * into dnsServers[0] and [1]. Returns AVE's result.
 */
// src: MH2 0x00308A30
// src: MH1 0x00236740
s32 NetDhcp_GetDns(char *domain, s32 *dnsServers) {
    return AveDhcp_GetDns(domain, dnsServers, dnsServers + 1);
}

s32 NetDhcp_GetRouter(s32 *out);


/*
 * Releases the DHCP address addrMask[0] (AveDhcp_Release); seen:
 * dhcpParam 5. Returns AVE's result.
 */
// src: MH2 0x00308A90
// src: MH1 0x002367A0
s32 NetDhcp_Release(s32 *addrMask, s32 dhcpParam) {
    return AveDhcp_Release(*addrMask, dhcpParam);
}

s32 NetIf_PollEvent(s32 *out);

s32 NetIf_GetEvent(s32 query, s32 *event);


/*
 * Acknowledges event (AveIf_AckEvent). Returns AVE's result (0 when
 * accepted).
 */
// src: MH2 0x00308B70
// src: MH1-SYM 0x00236880
s32 NetIf_AckEvent(s32 event) {
    return AveIf_AckEvent(event);
}

void NetSock_Lock(void);

void NetSock_Unlock(void);

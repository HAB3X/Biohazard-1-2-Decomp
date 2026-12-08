/* Thin NetTcp, NetPpp, NetEth, NetIf and NetDhcp calls over the AVE wrapper.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_if.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define NetIf_AckEvent CpInetDevSelect
#define NetTcp_Open CpInetTcpOpen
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

extern u8 D_003094AB[];
extern s32 Inet_interface_status[], Inet_interface_problem_status[];

s32 AvePpp_SetOption(s16 a, s16 len, void *src);

s32 NetTcp_Result(s32 result);

/*
 * Opens a TCP connection to dest's address and port (AveTcp_Open).
 * Returns the socket handle, or a negative AVE error.
 */
// src: MH2 0x00307950
// src: MH1-SYM 0x002355C0
s32 NetTcp_Open(NetAddr *dest) {
    return NetTcp_Result(AveTcp_Open(dest->addr, dest->port, dest->openArg));
}

/*
 * Sets AVE PPP option 1 (4 bytes) from *src. The dial-up passes 10.
 * Returns AVE's result.
 */
// src: MH2 0x00307F10
// src: MH1 0x00235C20
s16 NetPpp_SetOption1(void *src) {
    return AvePpp_SetOption(1, sizeof(s32), src);
}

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

/*
 * Reads AVE interface option 8 (4 bytes) into buf. Returns 0 when
 * exactly 4 bytes came back, else -1.
 */
// src: MH2 0x00308810
// src: MH1 0x00236520
s32 NetIf_GetOption8(void *buf) {
    return -(AveIf_GetOption(8, sizeof(s32), buf) != 4);
}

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

/*
 * Releases the DHCP address addrMask[0] (AveDhcp_Release); seen:
 * dhcpParam 5. Returns AVE's result.
 */
// src: MH2 0x00308A90
// src: MH1 0x002367A0
s32 NetDhcp_Release(s32 *addrMask, s32 dhcpParam) {
    return AveDhcp_Release(*addrMask, dhcpParam);
}

/*
 * Acknowledges event (AveIf_AckEvent). Returns AVE's result (0 when
 * accepted).
 */
// src: MH2 0x00308B70
// src: MH1-SYM 0x00236880
s32 NetIf_AckEvent(s32 event) {
    return AveIf_AckEvent(event);
}

/* Marks the network interface as up (status 3). */
s32 snap_state_enter_3_a(void) {
    Inet_interface_problem_status[0] = 0;
    Inet_interface_status[0] = 3;
    D_003094AB[0] = 1;
    return 0;
}

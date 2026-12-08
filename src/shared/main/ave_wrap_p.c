// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* The AVE TCP wrapper's calls that read results back: socket, PPP, DHCP, DNS and interface state.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/ave_wrap.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define AveDhcp_GetAddress Ave_DhcpGetIfInfo
#define AveDhcp_GetDns Ave_DhcpGetDns
#define AveDhcp_GetRouter Ave_DhcpGetGateway
#define AveDns_Init Ave_DnsInit
#define AveIf_GetOption Ave_DgGetOption
#define AveIf_PollEvent Ave_DgGetDeviceInfoNum
#define AvePpp_GetLinkState Ave_PppGetUsbDeviceId
#define AvePpp_GetStatus Ave_PppStatus
#define AveTcp_GetOption Ave_GetOpt
#define AveTcp_Status Ave_TcpStat
#define AveWrap_Call Ave_SifCallRpc
#define AveWrap_Lock Ave_SifCallRpcSemaWait
#define AveWrap_Unlock Ave_SifCallRpcSemaSignal
#define gAveWrapBuf SifRpcWork

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/ave.h"
#include "mh2/libkernl.h"

extern AveWrapBuf gAveWrapBuf;

void *memcpy(void *dst, void *src, u32 n);

char *strcpy(char *dst, char *src);

s16 AveWrap_Call(s32 funcNo, s32 sendSize, s32 recvSize);

void AveWrap_Lock(void);

void AveWrap_Unlock(void);

/*
 * Reads option number option of TCP connection sock
 * (AVE_FN_TCP_GET_OPTION). The result is the length of the option: when
 * it is no more than len, that many bytes are copied to dst. Returns the
 * result (negative on error).
 */
// src: MH2 0x00306390
// src: MH1 0x00233FD0
s16 AveTcp_GetOption(s16 sock, s16 option, s16 len, void *dst) {
    s16 callResult;
    AvePayload *payload;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->tcpOpt.sock = sock;
    payload->tcpOpt.option = option;
    payload->tcpOpt.len = len;
    callResult = AveWrap_Call(AVE_FN_TCP_GET_OPTION, 294, 294);
    if (callResult < 0) {
        AveWrap_Unlock();
        return callResult;
    }
    if (callResult <= len) {
        memcpy(dst, payload->tcpOpt.data, callResult);
    }
    AveWrap_Unlock();
    return callResult;
}

/*
 * Reads the state of TCP connection sock (AVE_FN_TCP_STATUS). On success
 * stores the connection state, the room left to send and the bytes
 * waiting to be read in *state, *sendSpace and *recvLen. Returns the
 * wrapper result (negative on error, the outputs then unchanged).
 */
// src: MH2 0x00306520
// src: MH1 0x002341B0
s16 AveTcp_Status(s16 sock, u16 *state, u16 *sendSpace, u16 *recvLen) {
    s16 callResult;
    AvePayload *payload;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->tcpStatus.sock = sock;
    callResult = AveWrap_Call(AVE_FN_TCP_STATUS, 42, 42);
    if (callResult < 0) {
        AveWrap_Unlock();
        return callResult;
    }
    *state = payload->tcpStatus.state;
    *sendSpace = payload->tcpStatus.sendSpace;
    *recvLen = payload->tcpStatus.recvLen;
    AveWrap_Unlock();
    return callResult;
}

/*
 * Reads the status of the PPP connection (AVE_FN_PPP_GET_STATUS) and
 * copies it to *out (AveInfo: phase, speed, error, the DNS servers PPP
 * was given). Returns the wrapper result (negative on error, *out then
 * unchanged).
 */
// src: MH2 0x00306B30
// src: MH1 0x002347D0
s16 AvePpp_GetStatus(AveInfo *out) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_PPP_GET_STATUS, 32, 76);
    if (callResult < 0) {
        AveWrap_Unlock();
        return callResult;
    }
    payload = &gAveWrapBuf.data;
    *out = payload->pppStatus;
    AveWrap_Unlock();
    return callResult;
}

/*
 * Reads one status word of the PPP device (AVE_FN_PPP_GET_LINK_STATE)
 * into *out. Returns the wrapper result; NetPpp_GetLinkState uses *out
 * only when the result is 1, and treats anything else as no device.
 */
// src: MH2 0x00306C00
// src: MH1 0x002348A0
s16 AvePpp_GetLinkState(s32 *out) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_PPP_GET_LINK_STATE, 32, 76);
    if (callResult < 0) {
        AveWrap_Unlock();
        return callResult;
    }
    payload = &gAveWrapBuf.data;
    *out = payload->linkState;
    AveWrap_Unlock();
    return callResult;
}

/*
 * Reads what DHCP gave for name resolution (AVE_FN_DHCP_GET_DNS): copies
 * the domain name string to domain and the two DNS server addresses to
 * *primaryDns and *secondaryDns. Returns the wrapper result (negative on error, the
 * outputs then unchanged).
 */
// src: MH2 0x00306EE0
// src: MH1 0x00234B80
s16 AveDhcp_GetDns(char *domain, s32 *primaryDns, s32 *secondaryDns) {
    s16 callResult;
    AvePayload *payload;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_DHCP_GET_DNS, 32, 296);
    if (callResult < 0) {
        AveWrap_Unlock();
        return callResult;
    }
    payload = &gAveWrapBuf.data;
    strcpy(domain, payload->dns.domain);
    *primaryDns = payload->dns.primaryDns;
    *secondaryDns = payload->dns.secondaryDns;
    AveWrap_Unlock();
    return callResult;
}

/*
 * Reads the router (gateway) address DHCP gave into *out
 * (AVE_FN_DHCP_GET_ROUTER). Returns the wrapper result (negative on
 * error, *out then unchanged).
 */
// src: MH2 0x00306F90
// src: MH1 0x00234C30
s16 AveDhcp_GetRouter(s32 *out) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_DHCP_GET_ROUTER, 32, 36);
    if (callResult < 0) {
        AveWrap_Unlock();
        return callResult;
    }
    payload = &gAveWrapBuf.data;
    *out = payload->router;
    AveWrap_Unlock();
    return callResult;
}

/*
 * Reads the address and netmask DHCP gave, and a third word (seen: its
 * caller drops it), into *address, *netmask and *broadcast
 * (AVE_FN_DHCP_GET_ADDRESS). Returns the wrapper result (negative on
 * error, the outputs then unchanged).
 */
// src: MH2 0x00307070
// src: MH1 0x00234D10
s16 AveDhcp_GetAddress(s32 *address, s32 *netmask, s32 *broadcast) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_DHCP_GET_ADDRESS, 32, 44);
    if (callResult < 0) {
        AveWrap_Unlock();
        return callResult;
    }
    payload = &gAveWrapBuf.data;
    *address = payload->ifAddr.address;
    *netmask = payload->ifAddr.netmask;
    *broadcast = payload->ifAddr.broadcast;
    AveWrap_Unlock();
    return callResult;
}

/*
 * Starts the resolver with domain name domain (an empty string when
 * NULL) and the DNS servers primaryDns and secondaryDns (AVE_FN_DNS_INIT). Returns
 * the wrapper result.
 */
// src: MH2 0x003071B0
// src: MH1 0x00234E50
s16 AveDns_Init(char *domain, s32 primaryDns, s32 secondaryDns) {
    AvePayload *payload;
    s16 callResult;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    if (domain != NULL) {
        strcpy(payload->dns.domain, domain);
    } else {
        payload->dns.domain[0] = 0;
    }
    payload->dns.primaryDns = primaryDns;
    payload->dns.secondaryDns = secondaryDns;
    callResult = AveWrap_Call(AVE_FN_DNS_INIT, 296, 32);
    AveWrap_Unlock();
    return callResult;
}

/*
 * Asks whether the interface has an event waiting
 * (AVE_FN_IF_POLL_EVENT); when the result is not negative stores the
 * first argument word of the reply in *out. Returns the wrapper result:
 * nonzero when an event is waiting (seen: NetIf_PollEvent).
 */
// src: MH2 0x003073C0
// src: MH1 0x00235060
s16 AveIf_PollEvent(s32 *out) {
    s16 callResult;

    AveWrap_Lock();
    callResult = AveWrap_Call(AVE_FN_IF_POLL_EVENT, 32, 32);
    if (0 <= callResult) {
        *out = gAveWrapBuf.arg[0];
    }
    AveWrap_Unlock();
    return callResult;
}

/*
 * Reads interface option number option (AVE_FN_IF_GET_OPTION). The
 * result is the length of the option: when it is no more than len, that
 * many bytes are copied to dst. Returns the result (negative on error).
 * Seen: option 8, 4 bytes, nonzero once the connection is usable.
 */
// src: MH2 0x00307510
// src: MH1 0x002351B0
s16 AveIf_GetOption(s32 option, s32 len, void *dst) {
    s16 callResult;
    AvePayload *payload;

    AveWrap_Lock();
    payload = &gAveWrapBuf.data;
    payload->ifOpt.option = option;
    payload->ifOpt.len = len;
    callResult = AveWrap_Call(AVE_FN_IF_GET_OPTION, 296, 296);
    if (callResult < 0) {
        AveWrap_Unlock();
        return callResult;
    }
    if (callResult <= len) {
        memcpy(dst, payload->ifOpt.data, callResult);
    }
    AveWrap_Unlock();
    return callResult;
}

/* Starts a DHCP request without waiting for the answer. */
s32 Ave_DhcpRequestNb(s32 a, s32 b) {
    s32 r;
    s32 *p;

    AveWrap_Lock();
    p = (s32 *)&gAveWrapBuf.data;
    p[0] = a;
#ifdef VERSION_F2
    p[1] = b;
    r = AveWrap_Call(0x36, 0x28, 0x20);
#else
    p[4] = b;
    r = AveWrap_Call(0x36, 0x34, 0x20);
#endif
    AveWrap_Unlock();
    return r;
}

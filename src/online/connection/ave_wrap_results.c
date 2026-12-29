// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | online > connection > ave_wrap_results.c */
/* The AVE network module's calls that read results back: a connection's options and state, and what the dial-up link
   (PPP), the automatic address service (DHCP), name lookup (DNS) and the network adapter report. AVE is Capcom's
   network code that runs on the PS2's second chip (the IOP); the main chip asks it through an RPC (a remote call: the
   request and its answer travel through a shared block, SifRpcWork). Every call here takes a lock first so only one
   request is out at a time (Ave_SifCallRpcSemaWait), makes the call, copies the answer and frees the lock. The game
   uses them while it connects to the online service and while it is connected. From Monster Hunter 2's decomp
   (mh2-decomp, CC0): src/sub_main/ave_wrap.c. */

#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/libkernl_2.h"
#include "collection_f2.h"
#include "ave_wrap_results_decls.h"


char *strcpy(char *dst, char *src);

#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
/* The USA builds' forms (see ave_wrap.c). Ave_TcpStat is with the library's TCP calls in regional/network. */

/* Ave_PppStatus: AVE TCP network module, dial-up connection (PPP) status.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_PppStatus(AveInfo *out) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_PPP_STATUS, 32, 76);
    *out = SifRpcRecv.data.pppStatus;
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppGetUsbDeviceId: AVE TCP network module, dial-up connection (PPP) get USB device ID.
   Reads the USB device id of the PPP (modem) device (AVE_FN_PPP_GET_USB_DEVICE_ID) into *out. Returns the wrapper
   result; CpInetPppGetUsbDeviceID uses *out only when the result is 1, and treats anything else as no device.
   This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_PppGetUsbDeviceId(s32 *out) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_PPP_GET_USB_DEVICE_ID, 32, 76);
    *out = SifRpcRecv.data.usbDeviceId;
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpGetDns: AVE TCP network module, automatic network address (DHCP) get DNS.
   Reads what DHCP gave for name resolution (AVE_FN_DHCP_GET_DNS): copies the domain name string to domain and the
   two DNS server addresses to *primaryDns and *secondaryDns. Returns the wrapper result (negative on error; the
   outputs are written either way). This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DhcpGetDns(char *domain, s32 *primaryDns, s32 *secondaryDns) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_GET_DNS, 32, 296);
    payload = &SifRpcRecv.data;
    strcpy(domain, payload->dns.domain);
    *primaryDns = payload->dns.primaryDns;
    *secondaryDns = payload->dns.secondaryDns;
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpGetGateway: AVE TCP network module, automatic network address (DHCP) get gateway.
   Reads the router (gateway) address DHCP gave into *out (AVE_FN_DHCP_GET_GATEWAY). Returns the wrapper result
   (negative on error; *out is written either way). This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DhcpGetGateway(s32 *out) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_GET_GATEWAY, 32, 36);
    *out = SifRpcRecv.data.router;
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Reads the address and netmask DHCP gave, and a third word (seen: its caller drops it), into *address, *netmask
   and *broadcast (AVE_FN_DHCP_GET_IF_INFO). Returns the wrapper result (negative on error; the outputs
   are written either way). This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DhcpGetIfInfo(s32 *address, s32 *netmask, s32 *broadcast) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DHCP_GET_IF_INFO, 32, 44);
    payload = &SifRpcRecv.data;
    *address = payload->ifAddr.address;
    *netmask = payload->ifAddr.netmask;
    *broadcast = payload->ifAddr.broadcast;
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsInit: AVE TCP network module, DNS set up.
   Starts the resolver with domain name domain (an empty string when NULL) and the DNS servers primaryDns and
   secondaryDns (AVE_FN_DNS_INIT). Returns the wrapper result. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DnsInit(char *domain, s32 primaryDns, s32 secondaryDns) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    if (domain != 0) {
        strcpy(payload->dns.domain, domain);
    } else {
        payload->dns.domain[0] = 0;
    }
    payload->dns.primaryDns = primaryDns;
    payload->dns.secondaryDns = secondaryDns;
    AVE_US_CALL(AVE_FN_DNS_INIT, 296, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Asks the AVE module how many device records it has for the network devices (AVE_FN_DG_GET_DEVICE_INFO_NUM) and
   stores the first word of the reply in *out, whatever the result. Returns the wrapper result;
   CpInetDevChanged reads 1 as "the devices changed". This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DgGetDeviceInfoNum(s32 *out) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DG_GET_DEVICE_INFO_NUM, 32, 32);
    *out = SifRpcRecv.arg[0];
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Here it sends nothing and copies nothing out: only the call's result comes back.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DgGetOption(void) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    AVE_US_CALL(AVE_FN_DG_GET_OPTION, 32, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Starts a DHCP request without waiting for the answer (AVE_FN_DHCP_REQUEST_NB), with the two words side
   by side in a 40-byte request, as in File 2. This is the USA form.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
s16 Ave_DhcpRequestNb(s32 address, s32 dhcpArg) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcSend.data;
    payload->dhcp.address = address;
    payload->dhcp.dhcpArg = dhcpArg;
    AVE_US_CALL(AVE_FN_DHCP_REQUEST_NB, 40, 32);
    callResult = SifRpcRecv.result.code;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}
#else

/* Reads one setting (option number `option`) of internet connection sock (AVE_FN_GET_OPT). The answer is the option's
   length in bytes: when it
   is no more than len, that many bytes are copied to dst. Answers that length, below 0 on an error. CpInetTcpGetOption
   uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306390
// src: MH1 0x00233FD0
s16 Ave_GetOpt(s16 sock, s16 option, s16 len, void *dst) {
    s16 callResult;
    AvePayload *payload;

    /* Take the lock, fill in the request and make the call. */
    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpOpt.sock = sock;
    payload->tcpOpt.option = option;
    payload->tcpOpt.len = len;
    callResult = Ave_SifCallRpc(AVE_FN_GET_OPT, 294, 294);
    /* An error: free the lock and pass it on. */
    if (callResult < 0) {
        Ave_SifCallRpcSemaSignal();
        return callResult;
    }
    if (callResult <= len) {
        memcpy(dst, payload->tcpOpt.data, callResult);
    }
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Reads the state of connection sock (AVE_FN_TCP_STAT): its state, the room left to send and the bytes waiting to be
   read, into the places state, sendSpace and recvLen point to. Answers the call's result (below 0 on an error, the
   outputs then as they were). Sony's layer that lets standard network code run on AVE (sceNetGlueConnect, Recv,
   Send) uses it, and so does CpInetTcpGetStatus.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306520
// src: MH1 0x002341B0
s16 Ave_TcpStat(s16 sock, u16 *state, u16 *sendSpace, u16 *recvLen) {
    s16 callResult;
    AvePayload *payload;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->tcpStatus.sock = sock;
    callResult = Ave_SifCallRpc(AVE_FN_TCP_STAT, 42, 42);
    if (callResult < 0) {
        Ave_SifCallRpcSemaSignal();
        return callResult;
    }
    *state = payload->tcpStatus.state;
    *sendSpace = payload->tcpStatus.sendSpace;
    *recvLen = payload->tcpStatus.recvLen;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppStatus: Ave_ stands for AVE TCP network module, Ppp for dial-up connection (PPP).
   Reads the dial-up link's state (AVE_FN_PPP_STATUS) into the record out points to: its phase (how far the dial-up
   has got), speed, error, and the addresses of the name look-up servers it was given. Answers the call's result (below
   0 on an error, *out then as it was). CpInetPppGetStatus and CpInetPppGetDns
   use it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306B30
// src: MH1 0x002347D0
s16 Ave_PppStatus(AveInfo *out) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_PPP_STATUS, 32, 76);
    if (callResult < 0) {
        Ave_SifCallRpcSemaSignal();
        return callResult;
    }
    payload = &SifRpcWork.data;
    *out = payload->pppStatus;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_PppGetUsbDeviceId: Ave_ stands for AVE TCP network module, Ppp for dial-up connection (PPP).
   Reads the number that names the dial-up device (the modem plugged into a USB socket; AVE_FN_PPP_GET_USB_DEVICE_ID)
   into the place out points to. Answers the call's
   result; CpInetPppGetUsbDeviceID uses *out only when it is 1, and takes anything else as no device.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306C00
// src: MH1 0x002348A0
s16 Ave_PppGetUsbDeviceId(s32 *out) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_PPP_GET_USB_DEVICE_ID, 32, 76);
    if (callResult < 0) {
        Ave_SifCallRpcSemaSignal();
        return callResult;
    }
    payload = &SifRpcWork.data;
    *out = payload->usbDeviceId;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpGetDns: Ave_ stands for AVE TCP network module, Dhcp for automatic network address (DHCP).
   Reads what DHCP gave for name look-up (AVE_FN_DHCP_GET_DNS): the local network's own name (its domain) into domain
   and the addresses of the two name look-up servers (which turn a name into an address) into primaryDns and
   secondaryDns. Answers the call's result (below 0 on an error, the outputs then as
   they were). CpInetDhcpGetDns uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306EE0
// src: MH1 0x00234B80
s16 Ave_DhcpGetDns(char *domain, s32 *primaryDns, s32 *secondaryDns) {
    s16 callResult;
    AvePayload *payload;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_GET_DNS, 32, 296);
    if (callResult < 0) {
        Ave_SifCallRpcSemaSignal();
        return callResult;
    }
    payload = &SifRpcWork.data;
    strcpy(domain, payload->dns.domain);
    *primaryDns = payload->dns.primaryDns;
    *secondaryDns = payload->dns.secondaryDns;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DhcpGetGateway: Ave_ stands for AVE TCP network module, Dhcp for automatic network address (DHCP).
   Reads the address of the router DHCP gave (the box that passes the console's traffic on to the internet) into the
   place out points to (AVE_FN_DHCP_GET_GATEWAY). Answers the call's result (below 0
   on an error, *out then as it was). CpInetDhcpGetGateway uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00306F90
// src: MH1 0x00234C30
s16 Ave_DhcpGetGateway(s32 *out) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_GET_GATEWAY, 32, 36);
    if (callResult < 0) {
        Ave_SifCallRpcSemaSignal();
        return callResult;
    }
    payload = &SifRpcWork.data;
    *out = payload->router;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Reads the address and netmask DHCP gave (the netmask says which part of the address names the local network), and
   a third 4-byte number (its caller drops it), into address, netmask and broadcast (AVE_FN_DHCP_GET_IF_INFO). Answers
   the call's result (below 0 on an error, the outputs then as they were).
   CpInetDhcpGetIfInfo uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307070
// src: MH1 0x00234D10
s16 Ave_DhcpGetIfInfo(s32 *address, s32 *netmask, s32 *broadcast) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DHCP_GET_IF_INFO, 32, 44);
    if (callResult < 0) {
        Ave_SifCallRpcSemaSignal();
        return callResult;
    }
    payload = &SifRpcWork.data;
    *address = payload->ifAddr.address;
    *netmask = payload->ifAddr.netmask;
    *broadcast = payload->ifAddr.broadcast;
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Ave_DnsInit: Ave_ stands for AVE TCP network module.
   Starts name look-up with the local network's name domain (an empty one when none is given) and the two name
   look-up servers' addresses primaryDns and secondaryDns
   (AVE_FN_DNS_INIT). Answers the call's result. CpInetDnsInitialize uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003071B0
// src: MH1 0x00234E50
s16 Ave_DnsInit(char *domain, s32 primaryDns, s32 secondaryDns) {
    AvePayload *payload;
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    if (domain != NULL) {
        strcpy(payload->dns.domain, domain);
    } else {
        payload->dns.domain[0] = 0;
    }
    payload->dns.primaryDns = primaryDns;
    payload->dns.secondaryDns = secondaryDns;
    callResult = Ave_SifCallRpc(AVE_FN_DNS_INIT, 296, 32);
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Asks AVE how many network adapters and modems it has records for (AVE_FN_DG_GET_DEVICE_INFO_NUM) and, when the
   result is not below 0, stores the answer's first 4-byte number in the place out points to. Answers the call's result;
   CpInetDevChanged reads 1 as "the
   devices changed".
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x003073C0
// src: MH1 0x00235060
s16 Ave_DgGetDeviceInfoNum(s32 *out) {
    s16 callResult;

    Ave_SifCallRpcSemaWait();
    callResult = Ave_SifCallRpc(AVE_FN_DG_GET_DEVICE_INFO_NUM, 32, 32);
    if (0 <= callResult) {
        *out = SifRpcWork.arg[0];
    }
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Reads one setting (option number `option`) of the network adapter (AVE_FN_DG_GET_OPTION). The answer is the option's
   length in bytes:
   when it is no more than len, that many bytes are copied to dst. Answers that length, below 0 on an error. Seen:
   option 8, 4 bytes, not 0 once the connection is usable. CpInetNdgGetStatus uses it.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH2 0x00307510
// src: MH1 0x002351B0
s16 Ave_DgGetOption(s32 option, s32 len, void *dst) {
    s16 callResult;
    AvePayload *payload;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
    payload->ifOpt.option = option;
    payload->ifOpt.len = len;
    callResult = Ave_SifCallRpc(AVE_FN_DG_GET_OPTION, 296, 296);
    if (callResult < 0) {
        Ave_SifCallRpcSemaSignal();
        return callResult;
    }
    if (callResult <= len) {
        memcpy(dst, payload->ifOpt.data, callResult);
    }
    Ave_SifCallRpcSemaSignal();
    return callResult;
}

/* Starts a DHCP request (asking the network for an address) without waiting for the answer (AVE_FN_DHCP_REQUEST_NB).
   Answers the call's result. CpInetDhcpRequestNb uses it.
   Name: from Monster Hunter 1's symbols.
   How the games differ: File 1's request record has 12 more bytes between the address and dhcpArg, so it sends 52
   bytes; File 2 sends 40.

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH1 0x00234CB0
s32 Ave_DhcpRequestNb(s32 address, s32 dhcpArg) {
    s32 r;
    AvePayload *payload;

    Ave_SifCallRpcSemaWait();
    payload = &SifRpcWork.data;
#ifdef VERSION_F2
    payload->dhcp.address = address;
    payload->dhcp.dhcpArg = dhcpArg;
    r = Ave_SifCallRpc(AVE_FN_DHCP_REQUEST_NB, 40, 32);
#else
    payload->dhcpF1.address = address;
    payload->dhcpF1.dhcpArg = dhcpArg;
    r = Ave_SifCallRpc(AVE_FN_DHCP_REQUEST_NB, 52, 32);
#endif
    Ave_SifCallRpcSemaSignal();
    return r;
}
#endif

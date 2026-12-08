/* The network connection state machine's device check and message handlers.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_connection.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define NetIf_AckEvent CpInetDevSelect
#define NetIf_GetState CpInetInterfaceGetStatus
#define NetDev_CheckLink _device_check
#define NetIf_GetEvent CpInetDevGetStatus
#define NetIf_PollEvent CpInetDevChanged
#define NetMsg_Dispatch InetConnectAllCore
#define Net_ClearHostCache InetDnsCacheInitialize
#define Net_DebugLog InetDbgPrint
#define gNetDevCur CurDevice

#include "mh2/common.h"
#include "mh2/yn.h"                /* NetDevice, gNetDevs */
#include "mh2/net_tcp.h"
#include "mh2/arena.h"
#include "mh2/net_connection.h"
#pragma optimization_level 4

void *memset(void *p, s32 c, u32 n);

extern s32 gNetHostCacheNext;

extern NetDevice *gNetDevCur;

typedef struct HostEntry {
    s8 name[256];             /* 0x000 */
    s32 addr;                   /* 0x100 */
} HostEntry;

extern HostEntry gNetHostCache[8];

typedef s32 (*NetMsgFn)(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2,
                        s8 *err);

extern NetMsgFn gNetMsgHandlers[];
u32 parse_ipv4_string(const char *s);
int strncmp(const char *a, const char *b, u32 n);
char *strncpy(char *d, const char *s, u32 n);
s32 CpInetDnsGetTicket(const char *name);
s32 CpInetDnsLookUp(s32 ticket, s32 *addr);
void CpInetDnsReleaseTicket(s32 ticket);
extern s16 D_0023BC5C;    /* the DNS query's ticket */
extern char D_0046A860[33];
extern NetMsgFn gNetMsgHandlers[4];

/* Empties Net_ResolveHost's cache (gNetHostCache). Returns 0. */
// src: MH2 0x0030B0C0
// src: MH1 0x00237B70
s32 Net_ClearHostCache(void) {
    memset(gNetHostCache, 0, 2080U);
    gNetHostCacheNext = 0;
    return 0;
}

/*
 * For an Ethernet device, checks for a link event; if there is one and the interface accepts
 * it, the event is stored in the device's status. Returns 0 if all is well (always 0 for
 * other device types), -1 when the event can't be read or acknowledged (status becomes -1)
 * or the poll fails.
 */
// src: MH2 0x0030B530
// src: MH1 0x00237F40
/* Resolves name to an address, a step a call: a dotted address or one of the last eight looked up at once, else a
   DNS query. *state and *timer are the caller's; 1 with *addr set, 0 while waiting, -1 on failure. */
// src: mh1-xbox InetDnsGetIPAddress
s32 resolve_host_name_step(s8 *state, s16 *timer, u32 *addr, char *name) {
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
        D_0023BC5C = CpInetDnsGetTicket(name);
        if (D_0023BC5C == -1) {
            return -1;
        }
        (*state)++;
        *timer = 0;
        break;
    case 1:
        r = CpInetDnsLookUp(D_0023BC5C, &ip);
        switch (r) {
        case -3:
            return 0;
        default:
        case -2:
        case -1:
            CpInetDnsReleaseTicket(D_0023BC5C);
            *state = 0;
            *timer = 0;
            return -1;
        case 1:
            CpInetDnsReleaseTicket(D_0023BC5C);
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

/* Polls the Ethernet device's link events; returns 0 for other device types. */
s32 NetDev_CheckLink(void) {
    s32 event[1];
    s32 status[1];
    s32 res;

    if (gNetDevCur->type != NET_DEV_ETHERNET) {
        return 0;
    }
    res = NetIf_PollEvent((s32 *)event);
    switch (res) {
    case 0:
        return 0;
    case 1:
        if ((NetIf_GetEvent(0, (s32 *)status) > 0) && (NetIf_GetState() == 0) && (NetIf_AckEvent(status[0]) == 0)) {
            gNetDevCur->status = status[0];
            return 0;
        }
        gNetDevCur->status = -1;
    default:
        return -1;
    }
}

#pragma rodata on

#pragma rodata off

/*
 * Logs (Net_DebugLog, compiled out) and runs the connection handler gNetMsgHandlers[*handler]
 * (NET_HANDLER_*), passing it gNetMsgState's step, disconnect step, timer, cancel count, two
 * retry counts and error code. Returns the handler's value (0 busy, NET_STEP_*).
 */
// src: MH2 0x0030B720
// src: MH1 0x00238110
s32 NetMsg_Dispatch(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2,
                    s8 *err) {
    Net_DebugLog(1, 27, 1, D_0046A860, *timer, *handler, *step, *discStep, *err);
    return gNetMsgHandlers[*handler](handler, step, discStep, timer, cancelHold, retries, retries2, err);
}

#pragma rodata on
#pragma explicit_zero_data on
#pragma explicit_zero_data reset
#pragma rodata off
#pragma rodata on
#pragma rodata off

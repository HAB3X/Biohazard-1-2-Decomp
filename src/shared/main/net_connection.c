/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_connection.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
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

void strncpy(char *dst, const char *src, u32 n);
void * memset(void *p, s32 c, u32 n);
extern s32 gNetHostCacheNext;
extern s16 gNetPppLineMode;
extern s32 gNetPppStatus;
extern u8 gNetTcpStatus;
extern s32 gNetSock;
extern NetMsgState gNetMsgState;
extern s32 gNetGateway;
extern s32 gNetNetmask;
extern s32 gNetIpAddr;
extern u8 gNetPppLineModeFirst;
extern u8 gNetPhyMode;
extern u8 gNetAuthKey;
extern u8 gNetAuthName;
extern s32 gNetDns2;
extern s32 gNetDns1;
extern s8 gNetDomain;
extern s8 gNetPppAuthText;
extern u8 gNetPppConfBuf;
extern u8 gNetPppFlagSaved;
extern s8 gNetLanMode;
extern NetDevice *gNetDevCur;

typedef struct HostEntry {
    s8 name[256];             /* 0x000 */
    s32 addr;                   /* 0x100 */
} HostEntry;

extern HostEntry gNetHostCache[8];
s32 atoi(s8 *s);
u32 strlen(s8 *s);

s32 net_inet_addr2(s8 *str);


/* Empties Net_ResolveHost's cache (gNetHostCache). Returns 0. */
// src: MH2 0x0030B0C0
// src: MH1 0x00237B70
s32 Net_ClearHostCache(void) {
    memset(gNetHostCache, 0, 2080U);
    gNetHostCacheNext = 0;
    return 0;
}

extern s16 gNetDnsReq;
s32 strncmp(s8 *a, s8 *b, s32 n);
s32 NetDns_Request(s8 *name);

s32 Net_ResolveHost(s8 *step, s16 *timer, s32 *out, s8 *name);

extern s32 gNetDhcpBuf[2];

void Net_InitDns(void);

void Net_ClearState(void);

s32 NetMsg_Update(void);


/*
 * For an Ethernet device, checks for a link event; if there is one and the interface accepts
 * it, the event is stored in the device's status. Returns 0 if all is well (always 0 for
 * other device types), -1 when the event can't be read or acknowledged (status becomes -1)
 * or the poll fails.
 */
// src: MH2 0x0030B530
// src: MH1 0x00237F40
s32 NetDev_CheckLink(void) {
    s32 event[1];
    s32 status[1];
    s32 res;

    if (gNetDevCur->type != NET_DEV_ETHERNET) {
        return 0;
    }
    res = NetIf_PollEvent((s32 *) event);
    switch (res) {
    case 0:
        return 0;
    case 1:
        if ((NetIf_GetEvent(0, (s32 *) status) > 0) && (NetIf_GetState() == 0) && (NetIf_AckEvent(status[0]) == 0)) {
            gNetDevCur->status = status[0];
            return 0;
        }
        gNetDevCur->status = -1;
    default:
        return -1;
    }
}

typedef struct NetPppConf {
    /* 0x00 */ NetAuthCfg auth;     /* auth.flag: NetPpp_TryOtherFlag toggles it */
    /* 0x08 */ NetModemCfg opts;    /* 4, 0, 0, 1, 1 */
    /* 0x12 */ u8 pad12[6];
    /* 0x18 */ NetDialCfg dial;
    /* 0x38 */ NetDialArg arg;      /* what NetPpp_Connect gets */
} NetPppConf;
extern NetPppConf gNetPppConf;

s32 NetPpp_TryOtherFlag(void);

s32 NetPpp_SaveFlag(void);

s32 NetPpp_NextLineMode(void);

typedef s32 (*NetMsgFn)(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2, s8 *err);
extern NetMsgFn gNetMsgHandlers[];

#pragma rodata on
extern char D_0046A860[33];
#pragma rodata off


/*
 * Logs (Net_DebugLog, compiled out) and runs the connection handler gNetMsgHandlers[*handler]
 * (NET_HANDLER_*), passing it gNetMsgState's step, disconnect step, timer, cancel count, two
 * retry counts and error code. Returns the handler's value (0 busy, NET_STEP_*).
 */
// src: MH2 0x0030B720
// src: MH1 0x00238110
s32 NetMsg_Dispatch(s8 *handler, s8 *step, s8 *discStep, s16 *timer, u16 *cancelHold, u16 *retries, u16 *retries2, s8 *err) {
    Net_DebugLog(1, 27, 1, D_0046A860, *timer, *handler, *step, *discStep, *err);
    return gNetMsgHandlers[*handler](handler, step, discStep, timer, cancelHold, retries, retries2, err);
}

typedef struct NetProgress {
    u8 cur;
    u8 max;
} NetProgress;
extern NetProgress gNetProgress;
extern s32 D_0059D61C;
extern s32 gNetIfOpt8;

s32 NetIf_Up(s32 mode, s32 kind);

#define NET_RESET(e)  \
    *err = (e);       \
    *handler = NET_HANDLER_DISCONNECT;         \
    *step = 0;          \
    *discStep = 0;         \
    *timer = 0;           \
    *cancelHold = 0;          \
    *retries = 0;          \
    *retries2 = 0

#pragma rodata on
#pragma explicit_zero_data on
extern char D_0046A888[1];
#pragma explicit_zero_data reset
#pragma rodata off

extern s16 gNetPppPhase;
extern s16 gNetPppError;

s32 Net_ConnectPppStep(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err);

s32 Net_ConnectLanStep(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s8 *err);

s32 Net_Disconnect(s8 *handler, s8 *step, s8 *discStep, s16 *timer, s16 *cancelHold, s16 *retries, s16 *retries2, s32 err);

#pragma rodata on
extern char D_0046A8C0[26];
#pragma rodata off

s32 Net_DisconnectStep(s8 *state, s16 *timer);

extern NetMsgFn gNetMsgHandlers[4];

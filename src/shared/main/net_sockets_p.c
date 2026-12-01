// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_sockets.c.
   The functions below compile to the same bytes as Outbreak's. MH2's names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of MH2's file is
   a declaration here. */
#define net_resolve sceNetGlueInetAddr
#define net_gethostbyname sceNetGlueGethostbyname
#define net_inet_aton sceNetGlueInetAton
#define net_htons sceNetGlueHtons
#define net_inet_addr ipaddr_from_string
#define NetSock_Unlock signal_http_static_sema
#define NetSock_Lock wait_http_static_sema
#define net_clear_host_cache CpInetHttpResolvCacheInitialize

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/net_tcp.h"
#include "mh2/ave.h"
#include "mh2/net_sockets.h"
#include "mh2/libkernl.h"

#pragma optimization_level 4

void strncpy(char *dst, const char *src, u32 n);
void * memset(void *p, s32 c, u32 n);
extern s32 gHostCacheNext;
extern s32 gNetHErrno;
extern s32 gNetErrno;

typedef struct HostEnt {
    s8 *h_name;                 /* 0x00 */
    s8 **h_aliases;             /* 0x04 */
    s32 h_addrtype;             /* 0x08 */
    s32 h_length;               /* 0x0C */
    s8 **h_addr_list;           /* 0x10 */
} HostEnt;

typedef struct HostSlot {
    s8 name[256];             /* 0x000 */
    s32 addr;                   /* 0x100 */
    u8 pad104[12];
    s8 *addrList[4];            /* 0x110 */
    HostEnt ent;                /* 0x120 */
} HostSlot;

extern HostSlot gHostCache[8];

s32 atoi(s8 *s);
u32 strlen(s8 *s);


/*
 * inet_addr(): the dotted-quad address in str, in network order. Returns 0 when str is not
 * one: a run of more than 3 digits, a fourth dot, or any other character.
 */
// src: MH2 0x00308BC0
// src: MH1-SYM 0x002368E0
s32 net_inet_addr(s8 *str) {
    s32 dots = 0;
    s32 digits = 0;
    s8 *cursor;
    u32 i;
    s32 ch;
    u8 oct0;
    u8 oct1;
    u8 oct2;
    u8 oct3;

    for (cursor = str; (ch = *cursor); cursor++) {
        if (ch >= '0' && ch <= '9') {
            if (++digits == 4) {
                return 0;
            }
        } else if (ch == '.') {
            if (++dots == 4) {
                return 0;
            }
            digits = 0;
        } else {
            return 0;
        }
    }
    i = 0;
    oct0 = atoi(str);
    for (; i < strlen(str) && str[i] != '.'; i++) {
    }
    if (i < strlen(str)) {
        i++;
    }
    oct1 = atoi(str + i);
    for (; i < strlen(str) && str[i] != '.'; i++) {
    }
    if (i < strlen(str)) {
        i++;
    }
    oct2 = atoi(str + i);
    for (; i < strlen(str) && str[i] != '.'; i++) {
    }
    if (i < strlen(str)) {
        i++;
    }
    oct3 = atoi(str + i);
    return ((oct3 << 24) & 0xFF000000) | (((oct2 << 16) & 0xFF0000) | ((oct0 & 0xFF) | ((oct1 << 8) & 0xFF00)));
}

s32 net_htons(s32 host16);

s32 net_inet_aton(char *str, s32 *out);

s32 * net_errno_ptr(void);

s32 * net_h_errno_ptr(void);

extern s32 gNetSockHandles[];
extern s32 gNetSockClose[8];

s32 net_cancel(s32 fd);

s32 net_unused_fail(void);

s32 net_socket(s32 domain, s32 type);

typedef struct SockAddr {
    u8 len;                     /* 0x0 */
    u8 family;                  /* 0x1 */
    u16 port;                   /* 0x2 */
    u32 addr;                   /* 0x4 */
} SockAddr;

s32 net_connect(s32 fd, SockAddr *addr, s32 addrLen);

s32 strncmp(s8 *a, s8 *b, s32 n);
s16 AveDns_Request(s8 *name);

s32 *net_gethostbyname(s8 *name);


/*
 * The address of host, in network order: a dotted address directly, otherwise a DNS lookup
 * (net_gethostbyname). Returns -1 when the lookup fails.
 */
// src: MH2 0x00309460
// src: MH1-SYM 0x00237180
s32 net_resolve(s8 *host) {
    HostEnt *hent;
    s32 inetAddr;
    u8 *addrBytes;

    inetAddr = net_inet_addr(host);
    if (inetAddr != 0) {
        return inetAddr;
    }
    hent = (HostEnt *)net_gethostbyname(host);
    if (hent == NULL) {
        return -1;
    }
    addrBytes = (u8 *)hent->h_addr_list[0];
    return ((addrBytes[3] << 24) & 0xFF000000) | (((addrBytes[2] << 16) & 0xFF0000) | (addrBytes[0] | ((addrBytes[1] << 8) & 0xFF00)));
}

s32 net_recv(s32 fd, void *buf, u32 len);

s64 net_send(s32 fd, void *data, u32 len);

s32 net_close(s32 fd);

s32 net_unused_ok1(void);

s32 net_unused_ok2(void);


/* Empties net_gethostbyname's cache (gHostCache), holding the socket lock. */
// src: MH2 0x00309A90
// src: MH1 0x002377B0
void net_clear_host_cache(void) {
    NetSock_Lock();
    memset(gHostCache, 0, 2464U);
    gHostCacheNext = 0;
    NetSock_Unlock();
}

extern s32 gNetSockWaitSema;

void Net_InitSockets(void);

extern s32 gNetSockWaitSema;
extern s32 gNetSockSema;

// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BSD-style sockets over AVE's TCP and DNS: inet_addr, socket, connect, send, receive, close, lookups and the lookup
   cache.
   From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_sockets.c. */
/* The donor's names for symbols the game's lists name otherwise. */
#define net_resolve sceNetGlueInetAddr
#define net_gethostbyname sceNetGlueGethostbyname
#define net_inet_addr ipaddr_from_string
#define NetSock_Unlock signal_http_static_sema
#define NetSock_Lock wait_http_static_sema
#define net_clear_host_cache CpInetHttpResolvCacheInitialize
#define net_cancel sceNetGlueAbort
#define net_socket sceNetGlueSocket
#define net_connect sceNetGlueConnect
#define net_recv sceNetGlueRecv
#define net_send sceNetGlueSend
#define net_close sceNetGlueShutdown
#define gNetSockHandles Fd_tbl
#define gNetSockClose Cancel_id
#define gNetErrno Err_no[0]
#define gNetHErrno Err_hno[0]
#define AveTcp_Open Ave_TcpOpen
#define AveTcp_Abort Ave_TcpAbort
#define AveTcp_Status Ave_TcpStat
#define AveTcp_Send Ave_TcpSend
#define AveTcp_Recv Ave_TcpRecv
#define AveTcp_Delete Ave_TcpDelete
#define AveDns_Request Ave_DnsGetTicket
#define AveDns_LookUp Ave_DnsLookUp
#define AveDns_Free Ave_DnsReleaseTicket
#define DelayThread(usec) http_wait_thread()   /* Outbreak's wait takes no time argument */

#include "mh2/common.h"
#include "mh2/sif.h"
#include "mh2/net_tcp.h"
#include "mh2/ave.h"
#include "mh2/net_sockets.h"
#include "mh2/libkernl.h"
extern s32 Err_no[4], Err_hno[4];
extern s32 Fd_tbl[3], Cancel_id[3];
#undef NET_SOCK_MAX
#define NET_SOCK_MAX 3   /* Fd_tbl and Cancel_id hold three sockets here (MH2 has eight) */
#undef NET_POLL_TRIES
#define NET_POLL_TRIES 16800   /* the polls a call waits at most (MH2: 3000) */
#pragma optimization_level 4

void *memset(void *p, s32 c, u32 n);

extern s32 gHostCacheNext;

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

s32 *net_gethostbyname(s8 *name);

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
    return ((addrBytes[3] << 24) & 0xFF000000) |
           (((addrBytes[2] << 16) & 0xFF0000) | (addrBytes[0] | ((addrBytes[1] << 8) & 0xFF00)));
}

/* Empties net_gethostbyname's cache (gHostCache), holding the socket lock. */
// src: MH2 0x00309A90
// src: MH1 0x002377B0
void net_clear_host_cache(void) {
    NetSock_Lock();
    memset(gHostCache, 0, 2464U);
    gHostCacheNext = 0;
    NetSock_Unlock();
}

/* Returns the address of the socket error number. */
s32 *__sceNetGlueErrnoLoc(void) {
    return Err_no;
}

/* Returns the address of the host lookup error number. */
s32 *__sceNetGlueHErrnoLoc(void) {
    return Err_hno;
}

/* Does nothing and returns -1: aborting a lookup is not supported. */
s32 sceNetGlueAbortResolver(void) {
    return -1;
}

/* Does nothing and returns 0. */
s32 sceNetGlueThreadInit(void) {
    return 0;
}

/* Does nothing and returns 0. */
s32 sceNetGlueThreadTerminate(void) {
    return 0;
}

typedef struct SockAddr {
    u8 len;                     /* 0x0 */
    u8 family;                  /* 0x1 */
    u16 port;                   /* 0x2 */
    u32 addr;                   /* 0x4 */
} SockAddr;

s32 strncmp(s8 *a, s8 *b, s32 n);
s16 AveDns_Request(s8 *name);

// src: MH2 src/sub_main/net_sockets.c net_cancel
/*
 * Asks for socket fd to be cancelled: sets gNetSockClose[fd] to 1, and the next
 * wait in net_connect, net_recv or net_gethostbyname fails with ECONNABORTED. Returns 0,
 * or -1 for a bad or free socket.
 */
s32 net_cancel(s32 fd) {
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        return -1;
    }
    NetSock_Lock();
    if (gNetSockHandles[fd] == NET_SOCK_OPENED) {
        gNetSockClose[fd] = 1;
        NetSock_Unlock();
        return 0;
    }
    NetSock_Unlock();
    if (gNetSockHandles[fd] < 0) {
        return -1;
    }
    NetSock_Lock();
    gNetSockClose[fd] = 1;
    NetSock_Unlock();
    return 0;
}

// src: MH2 src/sub_main/net_sockets.c net_socket
/*
 * socket(): takes a free slot of gNetSockHandles and marks it opened (-2). domain is
 * ignored. Returns the slot, or -1 with EINVAL (type other than stream) or ENOMEM
 * (all 3 slots in use).
 */
s32 net_socket(s32 domain, s32 type) {
    s32 i;

    if (type != 1) {
        gNetErrno = NET_EINVAL;
        return -1;
    }
    NetSock_Lock();
    for (i = 0; i < NET_SOCK_MAX; i++) {
        if (gNetSockHandles[i] == NET_SOCK_FREE) {
            break;
        }
    }
    if (i == NET_SOCK_MAX) {
        gNetErrno = NET_ENOMEM;
        NetSock_Unlock();
        return -1;
    }
    gNetSockHandles[i] = NET_SOCK_OPENED;
    NetSock_Unlock();
    return i;
}

// src: MH2 src/sub_main/net_sockets.c net_connect
/*
 * connect(): opens an AVE TCP connection for socket fd and polls it (at most
 * 16800 times, waiting between polls) while it is busy. Returns 0 once it is connected, or -1 with errno EBADF,
 * EHOSTUNREACH (open failed), ECONNABORTED (net_cancel) or ECONNRESET.
 */
s32 net_connect(s32 fd, SockAddr *addr, s32 addrLen) {
    s16 state;
    u16 sendSpace;
    s16 recvLen;
    s32 handle;
    s16 i;

    state = 0;
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        gNetErrno = NET_EBADF;
        return -1;
    }
    if (gNetSockHandles[fd] != NET_SOCK_OPENED) {
        gNetErrno = NET_EBADF;
        return -1;
    }
    handle = AveTcp_Open(addr->addr, addr->port, 0);
    if (handle < 0) {
        gNetErrno = NET_EHOSTUNREACH;
        return -1;
    }
    NetSock_Lock();
    gNetSockHandles[fd] = handle;
    NetSock_Unlock();
    i = 0;
    while (i++ < NET_POLL_TRIES) {
        NetSock_Lock();
        if (gNetSockClose[fd] == 1) {
            gNetSockClose[fd] = -1;
            gNetErrno = NET_ECONNABORTED;
            NetSock_Unlock();
            return -1;
        }
        NetSock_Unlock();
        if (AveTcp_Status(gNetSockHandles[fd], (u16 *)&state, &sendSpace, (u16 *)&recvLen) < 0) {
            gNetErrno = NET_ECONNRESET;
            return -1;
        }
        if (state != 2 && state != 3) {
            break;
        }
        DelayThread(NET_POLL_USEC);
    }
    if (state != 4) {
        gNetErrno = NET_ECONNRESET;
        return -1;
    }
    return 0;
}

// src: MH2 src/sub_main/net_sockets.c net_gethostbyname
/* gethostbyname(): from the cache, or a DNS request polled (until it answers, fails
 * or a socket is closed) whose answer is cached; the hostent, or NULL with h_errno (gNetHErrno). */
s32 *net_gethostbyname(s8 *name) {
    s16 i;
    s16 dnsId;
    s16 res;
    s16 k;
    HostSlot *slot;

    NetSock_Lock();
    for (i = 0, slot = gHostCache; i < 8; i++, slot++) {
        if (strncmp(slot->name, name, 256) == 0) {
            goto found;
        }
    }
    slot = &gHostCache[gHostCacheNext];
    dnsId = AveDns_Request(name);
    switch (dnsId) {
    case -33:
    case -1:
        gNetHErrno = -1;
        goto fail;
    }
    NetSock_Unlock();
    for (;;) {
        NetSock_Lock();
        for (k = 0; k < NET_SOCK_MAX; k++) {
            if (gNetSockClose[k] == 1) {
                gNetSockClose[k] = -1;
                AveDns_Free(dnsId);
                gNetHErrno = NET_ECONNABORTED;
                goto fail;
            }
        }
        res = AveDns_LookUp(dnsId, &slot->addr);
        switch (res) {
        case -6:
        case -1:
            AveDns_Free(dnsId);
            gNetHErrno = 1;
            goto fail;
        case -2:
            break;
        }
        if (0 < res) {
            AveDns_Free(dnsId);
            NetSock_Unlock();
            break;
        }
        NetSock_Unlock();
        DelayThread(NET_POLL_USEC);
    }
    NetSock_Lock();
    strncpy((char *)slot->name, (char *)name, 256);
    gHostCacheNext++;
    gHostCacheNext %= 8;
found:
    slot->ent.h_aliases = NULL;
    slot->ent.h_addrtype = 2;
    slot->ent.h_length = 4;
    slot->addrList[0] = (s8 *)&slot->addr;
    slot->ent.h_addr_list = slot->addrList;
    NetSock_Unlock();
    return (s32 *)&slot->ent;
fail:
    NetSock_Unlock();
    return NULL;
}

// src: MH2 src/sub_main/net_sockets.c net_recv
/*
 * recv(): polls until data is waiting or the peer has closed, then reads at most
 * len bytes. Returns the count (0 at end of stream), or -1 with errno EBADF, ECONNABORTED
 * (net_cancel) or ECONNRESET.
 */
s32 net_recv(s32 fd, void *buf, u32 len) {
    s16 state;
    u16 sendSpace;
    s16 avail;
    s16 i;
    s16 got;

    state = 0;
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        gNetErrno = NET_EBADF;
        return -1;
    }
    if (gNetSockHandles[fd] < 0) {
        gNetErrno = NET_EBADF;
        return -1;
    }
    for (;;) {
        NetSock_Lock();
        if (gNetSockClose[fd] == 1) {
            gNetSockClose[fd] = -1;
            gNetErrno = NET_ECONNABORTED;
            NetSock_Unlock();
            return -1;
        }
        NetSock_Unlock();
        i = 0;
        while (i++ < NET_POLL_TRIES) {
            if (AveTcp_Status(gNetSockHandles[fd], (u16 *)&state, &sendSpace, (u16 *)&avail) < 0) {
                gNetErrno = NET_ECONNRESET;
                return -1;
            }
            if (state != 2 && state != 3) {
                break;
            }
            DelayThread(NET_POLL_USEC);
        }
        if (state == 5) {
            if (avail == 0) {
                break;
            }
        } else if (state == -1) {
            if (avail == 0) {
                break;
            }
        } else if (state != 4) {
            gNetErrno = NET_ECONNRESET;
            return -1;
        }
        if (0 < avail) {
            break;
        }
        DelayThread(NET_POLL_USEC);
    }
    if (avail == 0) {
        got = 0;
    } else {
        if (avail < len) {
            len = avail;
        }
        got = AveTcp_Recv(gNetSockHandles[fd], buf, len);
        if (got < 0) {
            gNetErrno = NET_ECONNRESET;
            return -1;
        }
        if ((state == 5 || state == -1) && got == len && got == avail) {
            gNetErrno = NET_ECONNRESET;
        }
    }
    return got;
}

// src: MH2 src/sub_main/net_sockets.c net_send
/*
 * send(): polls (at most 16800 times, waiting between polls) while the socket is busy (state 2 or 3),
 * then sends len bytes. Returns len, or -1 with errno EBADF or ECONNRESET.
 */
s64 net_send(s32 fd, void *data, u32 len) {
    s16 state;
    u16 sendSpace;
    s16 recvLen;
    s16 i;
    s32 *handle;

    state = 0;
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        gNetErrno = NET_EBADF;
        return -1;
    }
    handle = &gNetSockHandles[fd];
    if (*handle < 0) {
        gNetErrno = NET_EBADF;
        return -1;
    }
    i = 0;
    while (i++ < NET_POLL_TRIES) {
        if (AveTcp_Status(*handle, (u16 *)&state, &sendSpace, (u16 *)&recvLen) < 0) {
            gNetErrno = NET_ECONNRESET;
            return -1;
        }
        if (state != 2 && state != 3) {
            break;
        }
        DelayThread(NET_POLL_USEC);
    }
    if (AveTcp_Send(*handle, data, len) < 0) {
        gNetErrno = NET_ECONNRESET;
        return -1;
    }
    return len;
}

// src: MH2 src/sub_main/net_sockets.c net_close
/*
 * close(): aborts and deletes fd's AVE TCP connection, and just frees a socket that never
 * connected. Returns 0, or -1 with EBADF for a bad or free socket.
 */
s32 net_close(s32 fd) {
    s32 *handle;

    if (fd < 0 || fd >= NET_SOCK_MAX) {
        gNetErrno = NET_EBADF;
        return -1;
    }
    NetSock_Lock();
    handle = &gNetSockHandles[fd];
    if (*handle == NET_SOCK_OPENED) {
        *handle = -1;
        gNetSockClose[fd] = -1;
        NetSock_Unlock();
        return 0;
    }
    NetSock_Unlock();
    if (*handle < 0) {
        gNetErrno = NET_EBADF;
        return -1;
    }
    NetSock_Lock();
    AveTcp_Abort(gNetSockHandles[fd]);
    AveTcp_Delete(gNetSockHandles[fd]);
    gNetSockHandles[fd] = NET_SOCK_FREE;
    gNetSockClose[fd] = -1;
    NetSock_Unlock();
    return 0;
}

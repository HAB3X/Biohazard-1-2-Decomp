// cc: mwcps2-3.0b52-030722 -O3,p -sdatathreshold 0 -str readonly
/* BOTH GAMES | online > connection > net_sockets_bsd.c */
/* The game's sockets. A socket is a numbered line to one computer on the network: open it, connect it, send and receive
   bytes, close it. Sony's web page library (lobby pages), the DNAS disc check (Sony's online check that the disc is
   real) and RSA's secure-connection library all talk through these functions, which pass the work to AVE, the network
   adaptor's driver (its TCP part keeps a connection; its DNS part looks a server's name up to get its number address).
   Also the cache of the last eight names looked up. There are three socket slots. Fd_tbl holds each slot's state or AVE
   connection number; Cancel_id marks a slot asked to stop. Every wait polls up to 16,800 times, with a short rest
   (http_wait_thread) between two polls. From Monster Hunter 2's decomp (mh2-decomp, CC0): src/sub_main/net_sockets.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "capcom/net_tcp.h"
#include "capcom/ave.h"
#include "capcom/net_sockets.h"
#include "capcom/libkernl_2.h"
#include "collection_f2.h"
#include "online_connection_decls.h"
#include "net_sockets_bsd_decls.h"

#undef NET_SOCK_MAX
/* match: the file is built at optimisation level 3 and raised to level 4 from here on, as the original was;
   building it all at either level changes sceNetGlueRecv and sceNetGlueSend. */
#pragma optimization_level 4

#define NET_SOCK_MAX 3   /* Fd_tbl and Cancel_id hold three sockets here (MH2 has eight) */
#undef NET_POLL_TRIES
#define NET_POLL_TRIES 16800   /* the polls a call waits at most (MH2: 3000) */


s32 atoi(s8 *s);

u32 strlen(s8 *s);

s32 *sceNetGlueGethostbyname(s8 *name);

/* Turns an address written as four numbers with dots ("192.168.0.1") into one 4-byte number, the four numbers in the
   order the network sends them. Answers 0 when str is not such an address: a number of four or more digits, a fourth
   dot or any other character. sceNetGlueInetAddr calls it first, before it asks DNS.
   Name: from the game's symbols (Monster Hunter 1's symbol table, the same library).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00308BC0
// src: MH1-SYM 0x002368E0
s32 ipaddr_from_string(s8 *str) {
    s32 dots = 0;
    s32 digits = 0;
    s8 *cursor;
    u32 i;
    s32 ch;
    u8 oct0;
    u8 oct1;
    u8 oct2;
    u8 oct3;

    /* Check the text: only digits and dots, at most three digits in a row and three dots. */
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
    /* Read the four numbers in turn; each loop steps past the next dot. */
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
    /* Pack the four numbers into one 4-byte number: the first number in the first byte (the lowest place). */
    return ((oct3 << 24) & 0xFF000000) | (((oct2 << 16) & 0xFF0000) | ((oct0 & 0xFF) | ((oct1 << 8) & 0xFF00)));
}

/* The number address of host: read directly when host is written as numbers with dots, else looked up by DNS
   (sceNetGlueGethostbyname; DNS is the internet's directory that turns a name into a number address). Answers -1 when
   the lookup fails. Sony's web library calls it before it connects to a page's server, when the lobby shows a web page.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00309460
// src: MH1-SYM 0x00237180
s32 sceNetGlueInetAddr(s8 *host) {
    HostEnt *hent;
    s32 inetAddr;
    u8 *addrBytes;

    /* Written as numbers: use them. */
    inetAddr = ipaddr_from_string(host);
    if (inetAddr != 0) {
        return inetAddr;
    }
    /* A name: ask DNS, and pack the answer's four bytes the same way. */
    hent = (HostEnt *)sceNetGlueGethostbyname(host);
    if (hent == NULL) {
        return -1;
    }
    addrBytes = (u8 *)hent->h_addr_list[0];
    return ((addrBytes[3] << 24) & 0xFF000000) |
           (((addrBytes[2] << 16) & 0xFF0000) | (addrBytes[0] | ((addrBytes[1] << 8) & 0xFF00)));
}

/* Empties the sockets' short memory of the last eight server names looked up and their number addresses (2,464 bytes:
   eight slots of 308 bytes), while it holds the sockets' lock (so no other job uses them meanwhile). The game calls it
   when it sets up the network and before the disc check.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH2 0x00309A90
// src: MH1 0x002377B0
void CpInetHttpResolvCacheInitialize(void) {
    wait_http_static_sema();
    memset(gHostCache, 0, 2464U);
    gHostCacheNext = 0;
    signal_http_static_sema();
}

/* Answers the place in memory that holds the number of the last socket error, so Sony's and RSA's libraries can read
   why a call failed (the standard "errno"). Sony's web library reads it after a socket call fails.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236B50
s32 *__sceNetGlueErrnoLoc(void) {
    return Err_no;
}

/* Answers the place in memory that holds the number of the last name lookup's error (the standard "h_errno"). Called
   when a connection opens (open_connection).
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236B60
s32 *__sceNetGlueHErrnoLoc(void) {
    return Err_hno;
}

/* Does nothing and answers -1: stopping a name lookup this way is not supported (sceNetGlueAbort does it). It is kept
   because Sony's web library expects every call of its set to exist and calls this one. Called when a web request is
   stopped (sceHTTPAbort).
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00236C50
s32 sceNetGlueAbortResolver(void) {
    return -1;
}

/* Does nothing and answers 0. Sony's web library calls it when one of its jobs (threads: tasks the console runs side by
   side) starts using the network, for set-up per job; these sockets need none, but the library expects the call.
   Name: from the game's symbols (Monster Hunter 1's symbol table). Called when a web connection or job starts.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00237790
s32 sceNetGlueThreadInit(void) {
    return 0;
}

/* Does nothing and answers 0: the closing partner of sceNetGlueThreadInit, kept because Sony's web library calls it.
   Name: from the game's symbols (Monster Hunter 1's symbol table). Called when a web connection or job ends.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002377A0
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

// src: MH2 src/sub_main/net_sockets.c sceNetGlueAbort
/* Asks a socket (fd: its number, 0 to 2, one of the three socket places) to stop: its next wait in sceNetGlueConnect,
   sceNetGlueRecv or sceNetGlueGethostbyname gives up with the error "connection aborted". Sony's web library and the
   disc check call it to cancel a page or a check. Answers 0, or -1 for a slot number out of range or a free slot.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
s32 sceNetGlueAbort(s32 fd) {
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        return -1;
    }
    wait_http_static_sema();
    /* Opened but not connected yet: mark it under the lock. */
    if (Fd_tbl[fd] == NET_SOCK_OPENED) {
        Cancel_id[fd] = 1;
        signal_http_static_sema();
        return 0;
    }
    signal_http_static_sema();
    /* A free slot has nothing to stop; a connected one is marked too. */
    if (Fd_tbl[fd] < 0) {
        return -1;
    }
    wait_http_static_sema();
    Cancel_id[fd] = 1;
    signal_http_static_sema();
    return 0;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueSocket
/* Opens a socket (a numbered line to one computer on the network: see the top of the file): takes the first free one of
   the three socket places and marks it opened. The first number (the address family) is not used. Answers the place
   number, or -1 with the error "invalid" (type is not 1, a stream connection) or "no memory" (all three slots in use).
   Sony's web library calls it before it connects to a page's server.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
s32 sceNetGlueSocket(s32 domain, s32 type) {
    s32 i;

    if (type != 1) {
        Err_no[0] = NET_EINVAL;
        return -1;
    }
    wait_http_static_sema();
    /* Find a free slot, under the lock. */
    for (i = 0; i < NET_SOCK_MAX; i++) {
        if (Fd_tbl[i] == NET_SOCK_FREE) {
            break;
        }
    }
    if (i == NET_SOCK_MAX) {
        Err_no[0] = NET_ENOMEM;
        signal_http_static_sema();
        return -1;
    }
    Fd_tbl[i] = NET_SOCK_OPENED;
    signal_http_static_sema();
    return i;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueConnect
/* Connects socket fd to the computer at addr (its address and port, the numbered door on that computer): opens an AVE
   connection and asks AVE again and again (with a short rest between) while AVE says it is still connecting (AVE's
   connection state 2 or 3). Answers 0 once it is connected (state 4), or -1 with the error "bad socket", "host
   unreachable" (the open failed), "connection aborted" (sceNetGlueAbort) or "connection reset" (anything else). Sony's
   web library calls it to reach a page's server.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
s32 sceNetGlueConnect(s32 fd, SockAddr *addr, s32 addrLen) {
    s16 state;
    u16 sendSpace;
    s16 recvLen;
    s32 handle;
    s16 i;

    state = 0;
    /* Only an opened, not yet connected slot can connect. */
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    if (Fd_tbl[fd] != NET_SOCK_OPENED) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    /* Ask AVE for a connection and keep its number in the slot. */
    handle = Ave_TcpOpen(addr->addr, addr->port, 0);
    if (handle < 0) {
        Err_no[0] = NET_EHOSTUNREACH;
        return -1;
    }
    wait_http_static_sema();
    Fd_tbl[fd] = handle;
    signal_http_static_sema();
    i = 0;
    /* Wait for it to finish connecting, giving up if the socket was asked to stop. */
    while (i++ < NET_POLL_TRIES) {
        wait_http_static_sema();
        if (Cancel_id[fd] == 1) {
            Cancel_id[fd] = -1;
            Err_no[0] = NET_ECONNABORTED;
            signal_http_static_sema();
            return -1;
        }
        signal_http_static_sema();
        if (Ave_TcpStat(Fd_tbl[fd], (u16 *)&state, &sendSpace, (u16 *)&recvLen) < 0) {
            Err_no[0] = NET_ECONNRESET;
            return -1;
        }
        if (state != 2 && state != 3) {
            break;
        }
        http_wait_thread();
    }
    /* Anything but "connected" at the end is a failure. */
    if (state != 4) {
        Err_no[0] = NET_ECONNRESET;
        return -1;
    }
    return 0;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueGethostbyname
/* Looks the server name up and answers its address record (a "hostent": the name and its number addresses, the form
   Sony's library reads), or nothing (NULL) with the lookup error set. A name in the memory of the last eight is
   answered at once. Otherwise it asks DNS (the internet's directory of names) and keeps asking until the answer comes,
   the lookup fails or any socket is asked to stop; the answer then goes in the memory's next place (eight, reused in
   turn). Sony's web library calls it to find a page's server. A name found in the memory and a new answer both go on to
   the same "found" part, which fills the address record; every failure goes to the same "fail" part, which gives the
   lock back.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Code note: the two jumps (gotos) are Monster Hunter 2's and are needed to rebuild the original code.

   Games: Both games.
   Versions: Japanese. */
s32 *sceNetGlueGethostbyname(s8 *name) {
    s16 i;
    s16 dnsId;
    s16 res;
    s16 k;
    HostSlot *slot;

    wait_http_static_sema();
    /* Look in the cache first. */
    for (i = 0, slot = gHostCache; i < 8; i++, slot++) {
        if (strncmp(slot->name, name, 256) == 0) {
            goto found;
        }
    }
    /* Not there: ask DNS for a ticket (a number for this question). */
    slot = &gHostCache[gHostCacheNext];
    dnsId = Ave_DnsGetTicket((char *)name);
    switch (dnsId) {
    case AVE_ERR_RPC:
    case -1:
        Err_hno[0] = -1;
        goto fail;
    }
    signal_http_static_sema();
    /* Poll for the answer. Any socket asked to stop ends the lookup. */
    for (;;) {
        wait_http_static_sema();
        for (k = 0; k < NET_SOCK_MAX; k++) {
            if (Cancel_id[k] == 1) {
                Cancel_id[k] = -1;
                Ave_DnsReleaseTicket(dnsId);
                Err_hno[0] = NET_ECONNABORTED;
                goto fail;
            }
        }
        /* -6 or -1: the name was not found. -2: no answer yet. Above 0: answered. */
        res = Ave_DnsLookUp(dnsId, &slot->addr);
        switch (res) {
        case -6:
        case -1:
            Ave_DnsReleaseTicket(dnsId);
            Err_hno[0] = 1;
            goto fail;
        case AVE_DNS_PENDING:
            break;
        }
        if (0 < res) {
            Ave_DnsReleaseTicket(dnsId);
            signal_http_static_sema();
            break;
        }
        signal_http_static_sema();
        http_wait_thread();
    }
    wait_http_static_sema();
    /* Keep the name with its answer and move the cache on one slot. */
    strncpy((char *)slot->name, (char *)name, 256);
    gHostCacheNext++;
    gHostCacheNext %= 8;
found:
    /* Fill the record: no other names, an internet address (2) of 4 bytes. */
    slot->ent.h_aliases = NULL;
    slot->ent.h_addrtype = 2;
    slot->ent.h_length = 4;
    slot->addrList[0] = (s8 *)&slot->addr;
    slot->ent.h_addr_list = slot->addrList;
    signal_http_static_sema();
    return (s32 *)&slot->ent;
fail:
    signal_http_static_sema();
    return NULL;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueRecv
/* Receives up to len bytes from socket fd into buf. Asks AVE again and again until bytes are waiting or the other
   computer has closed the connection. Answers the count (0 when the other side closed with nothing left), or -1 with
   the error "bad socket", "connection aborted" (sceNetGlueAbort) or "connection reset". Sony's web library, the disc
   check and the secure connections read pages and answers through it. Called each time the web code reads from the
   network.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
s32 sceNetGlueRecv(s32 fd, void *buf, u32 len) {
    s16 state;
    u16 sendSpace;
    s16 avail;
    s16 i;
    s16 got;

    state = 0;
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    if (Fd_tbl[fd] < 0) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    /* Wait for bytes: give up if the socket was asked to stop. */
    for (;;) {
        wait_http_static_sema();
        if (Cancel_id[fd] == 1) {
            Cancel_id[fd] = -1;
            Err_no[0] = NET_ECONNABORTED;
            signal_http_static_sema();
            return -1;
        }
        signal_http_static_sema();
        i = 0;
        /* Ask AVE how the connection stands; wait while it is busy (state 2 or 3). */
        while (i++ < NET_POLL_TRIES) {
            if (Ave_TcpStat(Fd_tbl[fd], (u16 *)&state, &sendSpace, (u16 *)&avail) < 0) {
                Err_no[0] = NET_ECONNRESET;
                return -1;
            }
            if (state != 2 && state != 3) {
                break;
            }
            http_wait_thread();
        }
        /* 5 or -1: the other side closed. With nothing waiting, stop with 0 bytes. 4 is connected; any other state is a
           failure. */
        if (state == 5) {
            if (avail == 0) {
                break;
            }
        } else if (state == -1) {
            if (avail == 0) {
                break;
            }
        } else if (state != 4) {
            Err_no[0] = NET_ECONNRESET;
            return -1;
        }
        if (0 < avail) {
            break;
        }
        http_wait_thread();
    }
    /* Read what is waiting, at most len bytes. */
    if (avail == 0) {
        got = 0;
    } else {
        if (avail < len) {
            len = avail;
        }
        got = Ave_TcpRecv(Fd_tbl[fd], buf, (s16)len);   /* Code note: the length is passed as a 2-byte number */
        if (got < 0) {
            Err_no[0] = NET_ECONNRESET;
            return -1;
        }
        /* Everything left was read from a closed connection: set "connection reset" for the next call, but still answer
           the bytes. */
        if ((state == 5 || state == -1) && got == len && got == avail) {
            Err_no[0] = NET_ECONNRESET;
        }
    }
    return got;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueSend
/* Sends len bytes from data on socket fd. Asks AVE again and again while the connection is still busy connecting (AVE's
   state 2 or 3), then hands the bytes to AVE. Answers len, or -1 with the error "bad socket" or "connection reset".
   Sony's web library, the disc check and the secure connections send through it.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
s64 sceNetGlueSend(s32 fd, void *data, u32 len) {
    s16 state;
    u16 sendSpace;
    s16 recvLen;
    s16 i;
    s32 *handle;

    state = 0;
    if (fd < 0 || fd >= NET_SOCK_MAX) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    handle = &Fd_tbl[fd];
    if (*handle < 0) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    i = 0;
    while (i++ < NET_POLL_TRIES) {
        if (Ave_TcpStat(*handle, (u16 *)&state, &sendSpace, (u16 *)&recvLen) < 0) {
            Err_no[0] = NET_ECONNRESET;
            return -1;
        }
        if (state != 2 && state != 3) {
            break;
        }
        http_wait_thread();
    }
    if ((s16)Ave_TcpSend(*handle, data, len) < 0) {   /* Code note: answer cut to 2 bytes, as in CpInetTcpSend */
        Err_no[0] = NET_ECONNRESET;
        return -1;
    }
    return len;
}

// src: MH2 src/sub_main/net_sockets.c sceNetGlueShutdown
/* Closes socket fd (its number, 0 to 2): a socket that never connected is just freed; a connected one has its AVE
   connection stopped and deleted first. Answers 0, or -1 with the error "bad socket" for a number out of range or a
   free socket. Sony's web library, the disc check and the secure connections call it when they finish with a server.
   Name: from the game's symbols (Monster Hunter 1's symbol table).
   Games: Both games.
   Versions: Japanese. */
s32 sceNetGlueShutdown(s32 fd) {
    s32 *handle;

    if (fd < 0 || fd >= NET_SOCK_MAX) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    wait_http_static_sema();
    handle = &Fd_tbl[fd];
    /* Opened only: free the slot. */
    if (*handle == NET_SOCK_OPENED) {
        *handle = -1;
        Cancel_id[fd] = -1;
        signal_http_static_sema();
        return 0;
    }
    signal_http_static_sema();
    if (*handle < 0) {
        Err_no[0] = NET_EBADF;
        return -1;
    }
    wait_http_static_sema();
    /* Connected: stop and delete AVE's connection, then free the slot. */
    Ave_TcpAbort(Fd_tbl[fd]);
    Ave_TcpDelete(Fd_tbl[fd]);
    Fd_tbl[fd] = NET_SOCK_FREE;
    Cancel_id[fd] = -1;
    signal_http_static_sema();
    return 0;
}

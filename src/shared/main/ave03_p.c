// cc: mwcps2-3.0b52-030722 -O4,p
/* The AVE TCP RPC: receiving from a socket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/ave03.c. */
#include "mh1/types.h"

extern u8 SifRpcWork[0x400];

void *memcpy();

void FlushCache();

s16 Ave_SifCallRpc();

int Ave_SifCallRpcSemaWait();

int Ave_SifCallRpcSemaSignal();

#define W32(o) (*(s32 *)(SifRpcWork + (o)))

/* Reads up to len bytes (at most 0x3CA at a time) from a TCP socket into buf and returns the count. */
// src: MH1 0x002343D0
int Ave_TcpRecv(s16 sock, void *buf, int len) {
    int r;
    s16 *p;
    int n;
    s16 l;

    l = len;
    if (l <= 0) {
        return 0;
    }
    Ave_SifCallRpcSemaWait();
    if (l > 0x3CA) {
        len = 0x3CA;
    }
    l = len;
    p = (s16 *)(SifRpcWork + 0x1C);
    p[0] = sock;
    p[1] = len;
    r = Ave_SifCallRpc(0x13, l + 0x26, l + 0x26);
    FlushCache(0);
    if ((s16)r < 0) {
        Ave_SifCallRpcSemaSignal();
        return r;
    }
    n = W32(0x18);
    if (n <= l) {
        len = (s16)n;
    }
    if (0 < (s16)len) {
        memcpy(buf, p + 2, (s16)len);
    }
    Ave_SifCallRpcSemaSignal();
    return len;
}

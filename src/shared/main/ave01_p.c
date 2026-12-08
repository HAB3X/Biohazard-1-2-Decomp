// cc: mwcps2-3.0b52-030722 -O4,p
/* The AVE TCP RPC: binding and calling it.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/ave01.c. */
#include "mh1/types.h"

typedef struct SEMAP {
    int cur, max, init, wait, attr, opt;
} SEMAP;

extern int Inet_rpc_sema[4];

extern s16 Inet_rpc_non_blocking_call_result[8];

extern s16 Inet_rpc_non_blocking_call_enable[8];

extern u8 SifRpcWork[0x400];

extern struct {
    u8 x00[0x24];
    int serve;
} Ave_wrap_sif;

void *memset();

int CreateSema();

int sceSifBindRpc();

int sceSifCallRpc();

s16 Ave_SifCallRpcNb();

int Ave_SifCallRpcEnd();

#define W16(o) (*(s16 *)(SifRpcWork + (o)))

int Ave_SifCallRpcEnd(void);

/* Creates the RPC semaphore if needed and binds to the network library's RPC server. */
// src: MH1 0x00233B10
s16 Ave_SifBindRpc(void) {
    SEMAP sp;
    volatile int i;

    if (Inet_rpc_sema[0] == 0) {
        memset(&sp, 0, 0x18);
        sp.init = 1;
        sp.max = 1;
        Inet_rpc_sema[0] = CreateSema(&sp);
    }
    Inet_rpc_non_blocking_call_enable[0] = 0;
    Inet_rpc_non_blocking_call_result[0] = 0;
    for (;;) {
        if (sceSifBindRpc(&Ave_wrap_sif, 0x1270030, 0) >= 0 && Ave_wrap_sif.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i != 0) {
            i--;
        }
    }
    return 0;
}

/* Calls the network library through RPC, waiting for the answer, or without waiting when non-blocking calls are
   on. */
// src: MH1 0x00233C10
s16 Ave_SifCallRpc(int cmd, int ssize, int rsize) {
    int r;

    if (Inet_rpc_non_blocking_call_enable[0] != 0) {
        return Ave_SifCallRpcNb(cmd, ssize, rsize);
    }
    r = sceSifCallRpc(&Ave_wrap_sif, cmd, 0, SifRpcWork, (16 - ssize % 16) + ssize, SifRpcWork,
                      (16 - rsize % 16) + rsize, 0, 0);
    if (r < 0) {
        return -33;
    }
    return W16(0x18);
}

/* Starts a non-blocking RPC call to the network library; returns -33 when the previous one is still running. */
// src: MH1 0x00233CD0
s16 Ave_SifCallRpcNb(int cmd, int ssize, int rsize) {
    int r;

    if (Ave_SifCallRpcEnd() == 0) {
        return -33;
    }
    r = sceSifCallRpc(&Ave_wrap_sif, cmd, 1, SifRpcWork, (16 - ssize % 16) + ssize, SifRpcWork,
                      (16 - rsize % 16) + rsize, 0, 0);
    if (r < 0) {
        return -33;
    }
    return 0;
}

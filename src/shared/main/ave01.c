/* The AVE TCP RPC: its semaphore and closing a socket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/ave01.c. */
#include "mh1/types.h"

extern int Inet_rpc_sema[4];

extern u8 SifRpcWork[0x400];

int WaitSema();

int SignalSema();

s16 Ave_SifCallRpc();

#define W16(o) (*(s16 *)(SifRpcWork + (o)))

s16 Ave_SifCallRpc(int cmd, int ssize, int rsize);

/* Waits for the semaphore that guards the network RPC buffer. */
// src: MH1 0x00233DD0
int Ave_SifCallRpcSemaWait(void) {
    return WaitSema(Inet_rpc_sema[0]);
}

/* Releases the semaphore that guards the network RPC buffer. */
// src: MH1 0x00233DE0
int Ave_SifCallRpcSemaSignal(void) {
    return SignalSema(Inet_rpc_sema[0]);
}

/* Asks the network library to close a TCP socket and returns its result. */
// src: MH1 0x00234110
s16 Ave_TcpClose(s16 sock) {
    s16 r;

    Ave_SifCallRpcSemaWait();
    W16(0x1C) = sock;
    r = Ave_SifCallRpc(0xB, 0x22, 0x20);
    Ave_SifCallRpcSemaSignal();
    return r;
}

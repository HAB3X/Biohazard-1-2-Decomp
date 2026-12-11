/* File 1: CpInet (the network library) start-up: clears the interface state and binds the AVE RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cpinet01.c. */
#include "mh1/types.h"

extern u8 Inet_device_change_flag[16];

extern s32 Inet_device_change_num[4];

extern s32 Inet_interface_problem_disable[4];

extern s32 Inet_interface_status[4];

int Ave_SifBindRpc();

/* Resets the network interface state and binds to the network library's RPC server. */
// src: MH1 0x00235260
int CpInetInitialize(void) {
    Inet_device_change_flag[0] = 0;
    Inet_device_change_num[0] = 0;
    Inet_interface_status[0] = 0;
    Inet_interface_problem_disable[0] = 0;
    Ave_SifBindRpc();
    return 0;
}

extern u8 SifRpcWork[0x400];
extern s32 D_00309084[];
extern s16 D_0030909C[];

void *memcpy();
s16 Ave_SifCallRpc();
int Ave_SifCallRpcSemaWait();
int Ave_SifCallRpcSemaSignal();

/* Sends len bytes on a TCP socket, at most 0x3CA per call, and returns the last call's result. */
int Ave_TcpSend(s16 sock, u8 *buf, s16 len);
#ifdef NON_MATCHING   /* 77 vs 90 instructions: the original keeps its 16-bit values sign-extended in 64-bit registers, uses one saved register fewer and does not fill the branch delay slots in the clamp and the wait loop */
int Ave_TcpSend(s16 sock, u8 *buf, s16 len) {
    s16 r;
    s16 n;
    s16 *p;
    volatile int wait;

    Ave_SifCallRpcSemaWait();
    p = D_0030909C;
    r = 0;
    p[0] = sock;
    while (len > 0) {
        n = len;
        if (n > 0x3CA) {
            n = 0x3CA;
        }
        p[1] = n;
        memcpy(p + 2, buf, n);
        *(s32 *)SifRpcWork = 0;
        D_00309084[0] = 0;
        r = Ave_SifCallRpc(0x10, n + 0x26, n + 0x26);
        if (r < 0) {
            Ave_SifCallRpcSemaSignal();
            return r;
        }
        len -= n;
        buf += n;
        if (len > 0) {
            for (wait = 0; wait < 10000; wait++) {
            }
        }
    }
    Ave_SifCallRpcSemaSignal();
    return r;
}
#endif

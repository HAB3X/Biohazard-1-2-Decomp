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

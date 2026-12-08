/* Network devices: initialises the CpInet RPC.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/netdev09.c. */
#include "mh1/types.h"

typedef struct {
    u8 unk0[0x24];
    void *serve;
} SifRpcClient;

int CpInetInitialize();
int sceSifBindRpc(SifRpcClient *client, int id, int mode);

// src: MH1 0x002339E0
/* Binds client to the IOP's RPC server id, retrying until the server is there. */
void bind_rpc_blocking(SifRpcClient *client, int id) {
    volatile int i;

    for (;;) {
        if (sceSifBindRpc(client, id, 0) >= 0 && client->serve != 0) {
            break;
        }
        i = 0x10000;
        i *= 0;
    }
}

/* Starts the network library. */
int rpc_initialize(void) {
    CpInetInitialize();
    return 0;
}

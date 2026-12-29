// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > ave_rpc_bind.c */
/* The AVE TCP RPC: binding and calling it.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/ave01.c. */
#include "capcom/common_9.h"
#include "capcom/sif_2.h"
#include "online_connection_decls.h"
#include "ave_rpc_bind_decls.h"


/* Ave_SifBindRpc: links the game to the network program ("AVE") on the console's second processor (Ave: AVE TCP network
   module; Sif: processor link (SIF); Rpc: remote call (RPC)).

   It makes the take-a-number lock for the shared block of memory if it does not exist yet, switches the "do not wait
   for answers" mode off, and then tries to make the link again and again until the network program is there, with a
   short pause between tries. Out: always 0. CpInetInitialize calls it once, when the game starts its network code.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Code note: the pause is a count down from 65,536 that does nothing else; "volatile" stops the compiler from
   removing it. */
// src: MH1 0x00233B10
s16 Ave_SifBindRpc(void) {
    struct SemaParam sp;
    volatile int i;

    if (Inet_rpc_sema[0] == 0) {
        memset(&sp, 0, sizeof(sp));
        sp.initCount = 1;
        sp.maxCount = 1;
        Inet_rpc_sema[0] = CreateSema(&sp);
    }
    Inet_rpc_non_blocking_call_enable[0] = 0;
    Inet_rpc_non_blocking_call_result[0] = 0;
    for (;;) {
        if (sceSifBindRpc(&Ave_wrap_sif, AVE_WRAP_RPC_ID, 0) >= 0 && Ave_wrap_sif.serve != 0) {
            break;
        }
        i = 0x10000;
        while (i != 0) {
            i--;
        }
    }
    return 0;
}

#if defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL)
/* Ave_SifCallRpc: AVE TCP network module, processor link (SIF) call remote call (RPC).
   Calls the network library through RPC and waits for the answer. send and recv are not used: what is sent is
   always SifRpcSend and the reply always SifRpcRecv.
   USA builds.

   Versions: The USA releases only.
   File 1's USA releases only; File 2's USA and PAL releases only. */
int Ave_SifCallRpc(int cmd, void *send, int ssize, void *recv, int rsize) {
    return sceSifCallRpc(&Ave_wrap_sif, cmd, 0, &SifRpcSend, (16 - ssize % 16) + ssize, &SifRpcRecv,
                         (16 - rsize % 16) + rsize, 0, 0);
}
#else

/* Ave_SifCallRpc: asks the network program to do one thing and waits for its answer (Ave: AVE TCP network module; Sif:
   processor link (SIF); Rpc: remote call (RPC)).

   Every Ave_ request in the game goes through it. The request and the answer both travel in the block of memory the
   two processors share (SifRpcWork). In: cmd, what to do; ssize and rsize, how
   many bytes of the block to send and to get back (each made a multiple of 16 by adding 1 to 16 bytes: a size that
   is already a multiple of 16 gets 16 more). Out: the network program's
   answer; AVE_ERR_RPC when the call itself failed. If the "do not wait" mode is on, the request is handed to
   Ave_SifCallRpcNb.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH1 0x00233C10
s16 Ave_SifCallRpc(int cmd, int ssize, int rsize) {
    int r;

    if (Inet_rpc_non_blocking_call_enable[0] != 0) {
        return Ave_SifCallRpcNb(cmd, ssize, rsize);
    }
    r = sceSifCallRpc(&Ave_wrap_sif, cmd, 0, &SifRpcWork, (16 - ssize % 16) + ssize, &SifRpcWork,
                      (16 - rsize % 16) + rsize, 0, 0);
    if (r < 0) {
        return AVE_ERR_RPC;
    }
    return SifRpcWork.result.code;
}

/* Ave_SifCallRpcNb: asks the network program to do one thing without waiting for the answer; the game looks for it
   later. In: as Ave_SifCallRpc. Out: 0 when the request was sent; AVE_ERR_RPC when the last request has not finished
   yet or the call failed. Ave_SifCallRpc hands requests to it while the game has the "do not wait" mode on.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH1 0x00233CD0
s16 Ave_SifCallRpcNb(int cmd, int ssize, int rsize) {
    int r;

    if (Ave_SifCallRpcEnd() == 0) {
        return AVE_ERR_RPC;
    }
    r = sceSifCallRpc(&Ave_wrap_sif, cmd, 1, &SifRpcWork, (16 - ssize % 16) + ssize, &SifRpcWork,
                      (16 - rsize % 16) + rsize, 0, 0);
    if (r < 0) {
        return AVE_ERR_RPC;
    }
    return 0;
}
#endif

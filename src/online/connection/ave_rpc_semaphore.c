/* BOTH GAMES | online > connection > ave_rpc_semaphore.c */
/* The AVE TCP RPC: its semaphore and closing a socket.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/ave01.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/common_9.h"
#include "capcom/ave.h"
#include "dnas2.h"
#include "online_connection_decls.h"
#include "ave_rpc_semaphore_decls.h"






/* Ave_SifCallRpcSemaWait: waits for a turn with the block of memory the game shares with the network program (Ave: AVE
   TCP network module; Sif: processor link (SIF); Rpc: remote call (RPC); Sema: semaphore). Only one part of the game
   may use it at a time (a "semaphore" is the take-a-number system for that). Every Ave_ request calls it first.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233DD0
void Ave_SifCallRpcSemaWait(void) {
    WaitSema(Inet_rpc_sema[0]);
}

/* Ave_SifCallRpcSemaSignal: gives the turn back, so the next part of the game waiting can go (Ave: AVE TCP network
   module; Sif: processor link (SIF); Rpc: remote call (RPC); Sema: semaphore). Every Ave_ request calls it when its
   answer is in.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233DE0
void Ave_SifCallRpcSemaSignal(void) {
    SignalSema(Inet_rpc_sema[0]);
}

#ifndef VERSION_F1_US   /* in regional/network for the US and PAL builds */

/* Ave_TcpClose: asks the network program to close one internet connection (Ave: AVE TCP network module). In: sock, the
   connection's number. Out: the network program's answer; below 0 is a failure. CpInetTcpClose calls it when the
   game disconnects and closes its connections.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: Both games.
   Versions: Japanese; not in File 1's USA releases. */
// src: MH1 0x00234110
s16 Ave_TcpClose(s16 sock) {
    s16 r;

    Ave_SifCallRpcSemaWait();
    /* Write the connection's number into the shared block and send it. 34 is how many bytes of the block go to the
       network program, 32 how many come back with its answer. */
    SifRpcWork.data.tcpIo.sock = sock;
    r = Ave_SifCallRpc(AVE_FN_TCP_CLOSE, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return r;
}
#endif

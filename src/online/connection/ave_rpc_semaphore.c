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






/* Ave_SifCallRpcSemaWait: AVE TCP network module, processor link (SIF) call remote call (RPC) semaphore wait.
   Waits for a turn with the block of memory the game shares with the network program. Only
   one part of the game may use it at a time (a "semaphore" is the take-a-number system for that).
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233DD0
void Ave_SifCallRpcSemaWait(void) {
    WaitSema(Inet_rpc_sema[0]);
}

/* Ave_SifCallRpcSemaSignal: AVE TCP network module, processor link (SIF) call remote call (RPC) semaphore signal.
   Gives the turn back, so the next part of the game waiting can go.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00233DE0
void Ave_SifCallRpcSemaSignal(void) {
    SignalSema(Inet_rpc_sema[0]);
}

/* Ave_TcpClose: AVE TCP network module, TCP close.
   Asks the network program to close one internet connection. In: sock, the connection's number. Out:
   the network program's answer; below 0 is a failure.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00234110
s16 Ave_TcpClose(s16 sock) {
    s16 r;

    Ave_SifCallRpcSemaWait();
    SifRpcWork.data.tcpIo.sock = sock;
    r = Ave_SifCallRpc(AVE_FN_TCP_CLOSE, 34, 32);
    Ave_SifCallRpcSemaSignal();
    return r;
}

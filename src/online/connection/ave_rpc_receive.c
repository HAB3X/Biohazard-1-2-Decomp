// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > ave_rpc_receive.c */
/* Receiving data from another computer over the internet: the other half of ave_tcp_send.c, which explains AVE, TCP,
   sockets and the shared block.

   Versions: Japanese.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/ave03.c. */
#include "capcom/common_9.h"
#include "collection_f2.h"
#include "ave_rpc_receive_decls.h"

#if !(defined(VERSION_F1_US) || defined(NETFRONT_REGIONAL))   /* in regional/network for the US and PAL builds */


/* Ave_TcpRecv: takes the bytes that have arrived on one internet connection.

   What the player sees: nothing; this is how everything the server and the other players say reaches the game.
   When the game runs it: whenever the online code looks for incoming data.
   In: sock, the connection's number; buf, where to put the bytes; len, how many it has room for. One call gives
   970 bytes at most (AVE_TCP_CHUNK_MAX, the room in the shared block).
   Out: how many bytes were put in buf (0 when len is 0 or less); below 0 is a failure.

   The lengths are kept as small whole numbers (from -32,768 to 32,767), with a second copy of the length (l), as
   the original code does; for the sizes used this changes no result.
   Name: from Monster Hunter 1's decomp (mh1-xbox).

   Versions: Japanese; not in File 1's USA releases.
   Not in File 1's USA releases; not in File 2's USA and PAL releases. */
// src: MH1 0x002343D0
int Ave_TcpRecv(s16 sock, void *buf, int len) {
    int r;
    AvePayload *p;
    int n;
    s16 l;

    l = len;
    if (l <= 0) {
        return 0;
    }
    /* Wait for our turn with the shared block, and ask for no more than fits in it. */
    Ave_SifCallRpcSemaWait();
    if (l > AVE_TCP_CHUNK_MAX) {
        len = AVE_TCP_CHUNK_MAX;
    }
    l = len;
    p = &SifRpcWork.data;
    p->tcpIo.sock = sock;
    p->tcpIo.len = len;
    /* Ask the network program for the bytes. The 38 is the size of the block's fixed front part. FlushCache makes
       the main processor forget its remembered copy of the block, so it reads what the other processor wrote. */
    r = Ave_SifCallRpc(AVE_FN_TCP_RECV, l + 38, l + 38);
    FlushCache(0);
    if ((s16)r < 0) {
        Ave_SifCallRpcSemaSignal();
        return r;
    }
    /* How many bytes really came (never more than asked for); copy them out and give up our turn. */
    n = SifRpcWork.result.len;
    if (n <= l) {
        len = (s16)n;
    }
    if (0 < (s16)len) {
        memcpy(buf, p->tcpIo.data, (s16)len);
    }
    Ave_SifCallRpcSemaSignal();
    return len;
}
#endif

/* BOTH GAMES | online > connection > cpinet_tcp_receive.c */
/* The network layer's "receive" call. From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026
   itsbigcforme67 and the mh1-xbox contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet10.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "online_connection_decls.h"
#include "cpinet_tcp_receive_decls.h"


/* CpInetTcpRecv: takes the bytes that have arrived on one internet connection. It hands the work to Ave_TcpRecv
   (ave_rpc_receive.c) and passes its answer through common_error, which notes any failure for the online screens.
   In: sock, the connection's number; buf, where to put the bytes; len, how many there is room for. Out: how many
   bytes came; below 0 is a failure.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   The game calls it while it reads the lobby server's messages and the online session's data.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x00235850
int CpInetTcpRecv(int sock, void *buf, int len) {
    return common_error((s16)Ave_TcpRecv((s16)sock, buf, len));
}

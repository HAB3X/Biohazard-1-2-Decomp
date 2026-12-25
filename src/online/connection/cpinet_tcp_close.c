// cc: mwcps2-3.0b52-030722 -O4,p
/* BOTH GAMES | online > connection > cpinet_tcp_close.c */
/* CpInet: closes a TCP socket and invalidates the handle.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; LICENSES/borrowed-mh1.txt): src/main/net/cpinet14.c.
   Games: Both games.
   Versions: Japanese. */
#include "capcom/types_4.h"
#include "online_connection_decls.h"



/* CpInetTcpClose: closes one internet connection (CpInet: network layer). In: sock, where the connection's number is
   kept. The number is always set to -1 ("no connection") afterwards, so the connection cannot be used by mistake. Out:
   0, or a failure number from the network program (below 0). A number already below 0 is not open: nothing is closed.
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   InetDisconnectAll calls it when the game leaves the network.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002358E0
int CpInetTcpClose(int *sock) {
    int r = 0;
    int t;

    t = *sock;
    if (0 <= t) {
        r = (s16)Ave_TcpClose((s16)t);
        *sock = -1;
        r = common_error(r);
    } else {
        *sock = -1;
    }
    return r;
}

// cc: mwcps2-3.0b52-030722 -O3,p -str readonly
/* BOTH GAMES | online > connection > cpinet_own.c */
/* Outbreak's own CpInet helpers (compiled -O3,p, unlike the MH1 files around them): TCP abort and delete
   after CpInetTcpClose (cpinet_tcp_close.c), and the HTTP thread's wait.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "online_connection_decls.h"
#include "capcom/ave.h"


s32 CpInetTcpDelete(s32 *sock);

/* CpInetTcpAbort: cuts one internet connection off at once, without the polite goodbye a normal close sends (CpInet:
   network layer). In: sock, the connection's number. Out: the network program's answer; below 0 is a failure.
   Name: from Monster Hunter 1's symbols.
   The game calls it when a connection is lost, fails or is given up (the connection-lost steps, the lobby
   connect steps).
   Games: Both games.
   Versions: Japanese. */
s32 CpInetTcpAbort(s32 sock) {
    return common_error((s16)Ave_TcpAbort((s16)sock));
}

/* CpInetTcpDelete: hands a closed internet connection's place back to the network program, so a new connection can
   use it (CpInet: network layer). In: sock, where the connection's number is kept; it is always set to -1 ("no
   connection") afterwards. Out: 0, or a failure number (below 0).
   Name: from Monster Hunter 1's symbols.
   The game calls it after closing or cutting off a connection.
   Games: Both games.
   Versions: Japanese. */
s32 CpInetTcpDelete(s32 *sock) {
    s32 r = 0;
    s32 t;

    t = *sock;
    if (0 <= t) {
        r = (s16)Ave_TcpDelete((s16)t);
        *sock = -1;
        r = common_error(r);
    } else {
        *sock = -1;
    }
    return r;
}

/* http_wait_thread: the web page fetcher's short rest between two looks at the network, so the rest of the game can
   run. The rest is 64 (0x40) ticks of the alarm clock; one tick is one line the TV draws, about 15,700 a second, so
   it lasts about 4 thousandths of a second.
   Name: from Monster Hunter 1's symbols.
   The network's connect, look-up, send and receive steps (net_sockets_bsd.c) call it while they wait.
   Games: Both games.
   Versions: Japanese. */
void http_wait_thread(void) {
    CpInetDelayThread(0x40);
}

/* CpInetHttpSignalThread: despite the name, it only waits: 64 ticks (lines the TV draws, about 4 thousandths of a
   second), so the web page fetcher's own job gets a turn while this one sleeps (CpInet: network layer).
   Name: from Monster Hunter 1's symbols.
   The web page tests (http_test_04, http_test_05 in cp_http.c) call it while they wait.
   Games: Both games.
   Versions: Japanese. */
// src: MH1 0x002378C0
void CpInetHttpSignalThread(void) {
    CpInetDelayThread(64);
}

// cc: mwcps2-3.0b52-030722 -O4,p
/* CpInet: closes a TCP socket and invalidates the handle.
   From Monster Hunter's decomp (mh1-xbox, MIT licence: Copyright (c) 2026 itsbigcforme67 and the mh1-xbox
   contributors; include/mh1/LICENSE): src/main/net/cpinet14.c. */
#include "mh1/types.h"

int Ave_TcpClose();

int common_error(int);

/* Closes a TCP socket, sets the handle to -1 and returns any error. */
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

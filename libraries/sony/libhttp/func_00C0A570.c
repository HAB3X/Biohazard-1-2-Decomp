// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C0A570.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPLibAbortIO aborts the connection's socket.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0A570.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */
#include "http/scehttp_2.h"

int sceNetGlueAbort(int sock);

/* Breaks off whatever a web connection is sending or receiving right now, if it has a network socket open. In:
   `conn`, the connection. Out: 0.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00C0A570.c func_00C0A570
int sceHTTPLibAbortIO(struct sceHTTPClient *conn) {
    if (conn->sock != -1) {
        sceNetGlueAbort(conn->sock);
    }
    return 0;
}

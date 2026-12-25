// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C0A570.c */
/* NETHTTP.BIN: Sony's HTTP library (libhttp): sceHTTPLibAbortIO aborts the connection's socket.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0A570.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/scehttp_2.h"

int sceNetGlueAbort(int sock);

/* Breaks off whatever a web connection is sending or receiving right now. sceHTTPAbort calls it when the player backs
   out while a page is loading. In: `conn`, the connection. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C0A570.c func_00C0A570
int sceHTTPLibAbortIO(struct sceHTTPClient *conn) {
    if (conn->sock != -1) {
        sceNetGlueAbort(conn->sock);
    }
    return 0;
}

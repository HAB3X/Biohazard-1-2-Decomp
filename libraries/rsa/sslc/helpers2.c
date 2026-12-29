// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > helpers2.c */
/* Source: decompiled for this project from the game's code; no donor.
   The words these comments use are explained in libraries/README.md. */
/* NETHTTP.BIN: libhttp's connect alarm handler. The name is the game's symbol lists' (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

void iSignalSema(int sema);

/* The alarm that ends a web connection attempt that takes too long: marks the connection as timed out and wakes the
   waiting job. Mark 4 in the connection's socket flags is the "timed out" mark.
   Name: Sony's, from Monster Hunter's symbol list. Used by the game's secure (HTTPS) online link; http_open passes it
   on to be called. */
int calarm_handler(int id, unsigned short time, int a, struct sceHTTPClient *conn) {
    conn->connect_alarm = -1;
    conn->sock_flags |= 4;
    iSignalSema(conn->connect_sema);
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > helpers2.c */
/* Source: decompiled for this project from the game's code; no donor.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */
/* NETHTTP.BIN: libhttp's connect alarm handler. The name is the game's symbol lists' (Monster Hunter's symbols). */
#include "http/scehttp_2.h"

void iSignalSema(int sema);

/* The alarm that ends a connection attempt that takes too long.
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
int calarm_handler(int id, unsigned short time, int a, struct sceHTTPClient *conn) {
    conn->connect_alarm = -1;
    conn->sock_flags |= 4;
    iSignalSema(conn->connect_sema);
    return 0;
}

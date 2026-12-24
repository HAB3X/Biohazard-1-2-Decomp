// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C0D0F0.c */
/* NETHTTP.BIN: Sony's HTTPS layer (libhttps): sceHTTPSRecv receives through the connection's SSL session.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0D0F0.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */
#include "http/scehttp_2.h"

int SSL_read(void *ssl, void *buf, unsigned int len);

/* Receives data over a secure (SSL, "https") connection, decrypted. In: `conn`, the connection; `buf`, `len`, where
   to put it and how much at most. Out: how many bytes came, or below 0 on error (and the connection's SSL error is
   set).
   Games: Both games (File 1's Japanese and US discs, and File 2).
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00C0D0F0.c func_00C0D0F0
int sceHTTPSRecv(struct sceHTTPClient *conn, void *buf, unsigned int len) {
    int ret = SSL_read(conn->ssl, buf, len);

    if (ret < 0) {
        conn->ssl_errnum = -2002;
    }
    return ret;
}

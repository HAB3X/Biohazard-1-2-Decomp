// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > sony > libhttp > func_00C0D138.c */
/* NETHTTP.BIN: Sony's HTTPS layer (libhttps): sceHTTPSClose shuts the connection's SSL session and context down.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00C0D138.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#include "http/scehttp_2.h"

int SSL_shutdown(void *ssl);
void SSL_free(void *ssl);
void SSL_CTX_free(void *ctx);

/* Closes the secure (SSL) side of a web connection: says goodbye to the server and frees the SSL library's records
   for it (the blocks of memory that hold the secure line's keys and state). sceHTTPClose calls it, and sceHTTPSOpen
   after a failed opening. In: `conn`. Out: 0.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00C0D138.c func_00C0D138
int sceHTTPSClose(struct sceHTTPClient *conn) {
    if (conn->ssl != 0) {
        SSL_shutdown(conn->ssl);
        SSL_free(conn->ssl);
        conn->ssl = 0;
    }
    if (conn->ssl_ctx != 0) {
        SSL_CTX_free(conn->ssl_ctx);
        conn->ssl_ctx = 0;
    }
    return 0;
}

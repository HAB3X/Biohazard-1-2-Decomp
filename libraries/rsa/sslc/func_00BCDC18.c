// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCDC18.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_accept.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDC18.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern void ssl_clear_internal(s32, s32);

extern s32 SSL_state(void *);

/* Runs the opening exchange as the server side, starting afresh when the connection is not already in one.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCDC18.c func_00BCDC18
void SSL_accept(s32 ssl) {
    if (!(SSL_state((void *)ssl) & 0x3000) || (SSL_state((void *)ssl) & 0x4000)) {
        ssl_clear_internal(ssl, 0);
    }
    ((SslcConn *)ssl)->method->ssl_accept(ssl);
}

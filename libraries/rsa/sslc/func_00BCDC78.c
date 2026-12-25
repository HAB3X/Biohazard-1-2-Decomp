// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCDC78.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDC78.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern void ssl_clear_internal(s32, s32);

extern s32 SSL_state(void *);

/* Runs the opening exchange as the client side, starting afresh when the connection is not already in one. This is
   what the game calls to open a secure connection.
   Name: from Monster Hunter 1's symbols (the same library).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCDC78.c func_00BCDC78
void SSL_connect(s32 ssl) {
    /* A connection not in a handshake (neither state bit 0x1000, connecting, nor 0x2000, accepting) or still before one
       (bit 0x4000) is reset first. Then the version's own connect step runs. */
    if (!(SSL_state((void *)ssl) & 0x3000) || (SSL_state((void *)ssl) & 0x4000)) {
        ssl_clear_internal(ssl, 0);
    }
    ((SslcConn *)ssl)->method->ssl_connect(ssl);
}

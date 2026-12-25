// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCDDA0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDDA0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern s32 SSL_state(void *);

/* Closes a secure connection politely, by its version's closing message. Out: 1 when done or when there is nothing
   to close.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by sceHTTPSClose.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCDDA0.c func_00BCDDA0
u32 SSL_shutdown(s32 ssl) {
    if (ssl != 0) {
        if (!(SSL_state((void *)ssl) & 0x3000) || (((SslcConn *)ssl)->options & 0x40000)) {
            return ((SslcConn *)ssl)->method->ssl_shutdown(ssl);
        }
        return 1;
    }
    return 1;
}

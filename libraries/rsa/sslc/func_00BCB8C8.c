// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCB8C8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_cleanup_key_block: wipes and frees the negotiated key block.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCB8C8.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BCB8C8 ssl3_cleanup_key_block
#include "http/ssl_lifetime.h"
#include "nethttp/sslc/mem.h"

extern void *memset(void *, int, unsigned int);

/* Wipes and frees the block of key material a connection made its keys from.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl3_tmp_free.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCB8C8.c func_00BCB8C8
void ssl3_cleanup_key_block(SSL *ssl) {
    if (ssl->s3->keyBlock) {
        memset(ssl->s3->keyBlock, 0, ssl->s3->keyBlockLength);
        R_free(ssl->s3->keyBlock);
        ssl->s3->keyBlock = 0;
    }
    ssl->s3->keyBlockLength = 0;
}

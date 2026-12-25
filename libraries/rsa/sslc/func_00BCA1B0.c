// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCA1B0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl2_clear: resets an SSL 2 connection's state, keeping its two buffers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCA1B0.c.
   Words: SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and
   certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssl_lifetime.h"

extern void *memset(void *, int, u32);

/* Resets a connection's SSL 2 state for a new connection, keeping its read and write areas.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCA1B0.c func_00BCA1B0
void ssl2_clear(SSL *ssl) {
    SSL2_CTX *state = ssl->s2;
    u8 *readBuffer = state->rbuf, *writeBuffer = state->wbuf;
    memset(state, 0, sizeof(*state));
    state->wbuf = writeBuffer;
    state->rbuf = readBuffer;
    state->clear_text = 1;
    ssl->packet = readBuffer;
    ssl->version = 2;
    ssl->packetLength = 0;
    ssl->s2->wlength = 0;
}

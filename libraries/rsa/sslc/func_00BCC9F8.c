// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCC9F8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_put_cipher_by_char: writes the two wire bytes of an SSL 3 cipher; 0 for another protocol's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC9F8.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); SSL, TLS, handshake: the agreed
   way two computers set up a scrambled link; the opening exchange of keys and certificates is the handshake. SSL 2, SSL
   3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Writes an SSL 3 cipher choice's 2-byte code. Out: 2; 0 for a choice that is not SSL 3's.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   sslc_extra_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCC9F8.c func_00BCC9F8
int ssl3_put_cipher_by_char(SSL_CIPHER *c, unsigned char *p) {
    long l;
    if (p != 0) {
        l = c->id;
        if ((l & 0xff000000) != 0x03000000) {
            return 0;
        }
        p[0] = ((unsigned char)(l >> 8L)) & 0xFF;
        p[1] = ((unsigned char)l) & 0xFF;
    }
    return 2;
}

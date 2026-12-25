// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC7E78.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl23_get_cipher_by_char: finds a cipher by its three wire bytes among SSL 3's, then SSL 2's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7E78.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); SSL, TLS, handshake: the agreed
   way two computers set up a scrambled link; the opening exchange of keys and certificates is the handshake. SSL 2, SSL
   3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern SSL_CIPHER *ssl2_get_cipher_by_char(unsigned char *p);

extern SSL_CIPHER *ssl3_get_cipher_by_char(unsigned char *p);

extern int ssl3_num_ciphers(void);

/* Finds a cipher choice from its 3-byte code on the line, looking in SSL 3's list and then SSL 2's.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   sslc_extra_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC7E78.c func_00BC7E78
SSL_CIPHER *ssl23_get_cipher_by_char(unsigned char *p) {
    SSL_CIPHER c;
    SSL_CIPHER *cp;
    unsigned long id;
    int n;
    n = ssl3_num_ciphers();
    id = ((0x03000000 | (((unsigned long)p[0]) << 16L)) | (((unsigned long)p[1]) << 8L)) | ((unsigned long)p[2]);
    c.id = id;
    cp = ssl3_get_cipher_by_char(p);
    if (cp == 0) {
        cp = ssl2_get_cipher_by_char(p);
    }
    return cp;
}

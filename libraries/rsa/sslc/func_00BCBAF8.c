// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCBAF8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_final_finish_mac: the FINISHED value, the MD5 handshake MAC followed by the SHA-1 one; 0 when either fails.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCBAF8.c.
   Words: digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); SSL, TLS,
   handshake: the agreed way two computers set up a scrambled link; the opening exchange of keys and certificates is the
   handshake. SSL 2, SSL 3 and TLS 1 are its versions. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern s32 ssl3_handshake_mac(void *, const void *, const void *, s32, u8 *);

/* Works out the fingerprint for a closing message: the MD5 part followed by the SHA-1 part. Out: the total length,
   or 0 on failure.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   sslc_lib_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCBAF8.c func_00BCBAF8
s32 ssl3_final_finish_mac(void *ssl, const void *first, const void *second, const void *data, s32 size, u8 *out) {
    s32 a, b;
    a = ssl3_handshake_mac(ssl, first, data, size, out);
    if (a) {
        b = ssl3_handshake_mac(ssl, second, data, size, out + a);
        if (b) {
            return a + b;
        }
    }
    return 0;
}

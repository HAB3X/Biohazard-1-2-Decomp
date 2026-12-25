// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB4EA8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   CRYPTO_get_ex_data: one slot of an object's extra data, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4EA8.c.
   Words: extra data (ex_data): numbered places where the program using the library can hang its own values on a record.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Reads a value from one of a record's numbered extra-data slots. Out: the value, or 0.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by CRYPTO_dup_ex_data,
   CRYPTO_free_ex_data and 3 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB4EA8.c func_00BB4EA8
char *CRYPTO_get_ex_data(CRYPTO_EX_DATA *ad, int idx) {
    if (ad->sk == 0) {
        return 0;
    } else if (idx >= ad->sk->num) {
        return 0;
    } else {
        return ad->sk->data[idx];
    }
}

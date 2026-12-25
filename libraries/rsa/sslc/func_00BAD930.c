// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAD930.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from RCOM 1.1.0, the maths part under it
   (scrambling, fingerprints, big numbers). The game uses the library for its HTTPS link, the encrypted web link to the
   online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   crypto_sslc_random_gen_rand: draws bytes from RCOM's default random generator.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAD930.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void *R_rand_get_default(void);

extern u32 R_rand_bytes(void *, u32, u32);

/* Fetches random bytes from the library's source of random numbers. Out: 0.
   Name: from Monster Hunter 1's symbols (the same library).
   Used to scramble or fingerprint the data of the game's HTTPS link. Nothing calls it by name; it sits in a table of
   functions (in sslc_lib_tables_f1.c) and runs from there.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAD930.c func_00BAD930
s32 crypto_sslc_random_gen_rand(void *context, u32 first, u32 second, u32 *out) {
    /* first is how many bytes are wanted and second is where they go; the default source fills them, and its answer
       goes to *out. */
    *out = R_rand_bytes(R_rand_get_default(), second, first);
    return 0;
}

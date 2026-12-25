// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC5F68.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A random-byte maker is a record of
   routines and their state that make random bytes, for keys and secure connections. SHA-1 is a fingerprint sum: it
   boils any data down to 20 bytes that change when any bit of the data does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define D_00C3F208 D_007186C8
#define D_00C3F240 md_rand_sha1
#define func_00BB6928 EVP_sha1_digest
#define func_00BC6428 md_ctrl
#include "http/byte_generator.h"

extern PalRandomState D_007186C8;

extern HttpsByteSource md_rand_sha1;

/* Gives the library's random-byte maker built on the SHA-1 fingerprint sum, setting it up the first time: copies its
   seed, picks SHA-1, and tells it to start (request 16, setting 2). Out: the maker.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC5F68.c func_00BC5F68
HttpsByteSource *R_rand_meth_sha1(s32 argument) {
    if (!(D_007186C8.flags & 2)) {
        s32 mode = 2;
        D_007186C8.flags |= 2;
        D_007186C8.secondarySeed = D_007186C8.seed;
        D_007186C8.method = EVP_sha1_digest();
        D_007186C8.digest = 0;
        md_ctrl(&md_rand_sha1, 16, &mode);
    }
    return &md_rand_sha1;
}

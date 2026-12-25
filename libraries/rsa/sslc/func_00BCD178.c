// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD178.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_library_init: resets the feature flags, registers the algorithms and certificate provider, starts the big
   number library, makes the SHA-1 generator the default and enables time.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD178.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   digest: a fingerprint, a short number worked out from data (MD2, MD5 and SHA-1 are three ways); provider (slot N):
   the table of certificate functions SSLCERT_normal_setup installs, one numbered slot per job. Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern s32 BN_default_init(void);

extern s32 SSLCERT_normal_setup(void);

M2C_UNK R_rand_set_default(s32);

s32 R_rand_meth_sha1(M2C_UNK);

extern void SSL_library_evp_setup(void);

extern s32 SSL_feature_reset(void);

extern void SSL_enable_time(void);

/* Starts the secure-connection library: resets its feature switches, registers its scrambling and fingerprint methods,
   fills the certificate function table, starts the big-number code, makes SHA-1 the random source and switches on
   time keeping. No error texts are loaded. The
   game calls it once before its first secure connection. Out: 1.
   Name: from Monster Hunter 1's symbols (the same library).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD178.c func_00BCD178
s32 SSL_library_init(void) {
    SSL_feature_reset();
    SSL_library_evp_setup();
    SSLCERT_normal_setup();
    BN_default_init();
    R_rand_set_default(R_rand_meth_sha1(0));
    SSL_enable_time();
    return 1;
}

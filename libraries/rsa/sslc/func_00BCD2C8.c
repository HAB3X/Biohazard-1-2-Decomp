// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD2C8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_library_cleanup: releases what SSL_library_init and the library's tables hold: ciphers, the random generator,
   object names, extra data and errors.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD2C8.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); object number (NID): SSL-C's own
   number for one standard name, such as an algorithm or a certificate field; extra data (ex_data): numbered places
   where the program using the library can hang its own values on a record. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern void *R_rand_get_default(void);

extern void EVP_OBJ_cleanup(void), R_rand_free(void *), OBJ_NAME_cleanup(s32), OBJ_cleanup(void),
    SSLCERT_STORE_CTX_cleanup_ex_data(void), SSL_feature_reset(void), ERR_remove_state(s32), ERR_free_strings(void);

/* Shuts the secure-connection library down: empties the method tables, the random-number source and the error lists.
   Out: 1.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by sceHTTPSTerminate.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD2C8.c func_00BCD2C8
s32 SSL_library_cleanup(void) {
    EVP_OBJ_cleanup();
    R_rand_free(R_rand_get_default());
    OBJ_NAME_cleanup(-1);
    OBJ_cleanup();
    SSLCERT_STORE_CTX_cleanup_ex_data();
    SSL_feature_reset();
    ERR_remove_state(0);
    ERR_free_strings();
    return 1;
}

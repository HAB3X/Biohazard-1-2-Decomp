// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BCD178.c */
/* netdnas: initialises the SSL library: its features, algorithms, certificate setup, big numbers and default random
   generator.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - secure web program (nethttp): the program on the disc (PROG/NETHTTP.BIN) that fetches the online login pages over a
     secure connection.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - fingerprint (digest: MD5, SHA-1): a short sum worked out from data; any change to the data changes the sum.
   - scrambling method (cipher: DES, triple DES, RC2, RC4): a way of scrambling data with a key so only a key holder can
     read it.
   - big number (BIGNUM): a number too large for one machine word, kept as a row of pieces of 64 bits each, lowest piece
     first.
   - function table, method: a record listing the functions that do one kind of job, so the library can swap one kind
     for another.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern s32 func_006FF258(void);               /* SSL_feature_reset */
extern void func_006FD180(void);              /* SSL_library_evp_setup */
extern s32 func_006DBC10(void);               /* SSLCERT_normal_setup */
extern s32 func_006D9940(void);               /* BN_default_init */
extern void *func_006F5F20(s32 argument);
extern s32 func_006F0D80(const void *source); /* R_rand_set_default */
extern s32 func_0070B020(void);               /* SSL_enable_time */

/* Starts the secure-connection library, in six steps (the secure web program's copy names them): reset the feature
   switches (SSL_feature_reset); register the scrambling and fingerprint methods (SSL_library_evp_setup); fill the
   certificate function table (SSLCERT_normal_setup); set up big-number sums (BN_default_init); pick SHA-1 based
   random numbers as the default source (R_rand_set_default); switch the clock on (SSL_enable_time). The game calls it
   once before its first secure connection. Out: 1.
   Likely library name: SSL_library_init. The secure web program has the same code under that name; this copy keeps its
   address as its name, because that name is already taken.
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD178.c func_00BCD178
s32 func_006FD130(void) {
    func_006FF258();
    func_006FD180();
    func_006DBC10();
    func_006D9940();
    func_006F0D80(func_006F5F20(0));
    func_0070B020();
    return 1;
}

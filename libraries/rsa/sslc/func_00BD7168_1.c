// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD7168_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SIO_sock_should_retry: for a result of 0 or -1, whether the socket error is a temporary condition.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD7168.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

s32 *__sceNetGlueErrnoLoc(s32);

s32 SIO_sock_non_fatal_error(s32);

/* Says whether a network read or write that gave 0 or -1 only needs trying again, by the error it left.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by sock_read and sock_write.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD7168.c func_00BD7168
s32 SIO_sock_should_retry(s32 result) {
    s32 failed;

    failed = (u32)(result + 1) < 2U;
    if (failed != 0) {
        return SIO_sock_non_fatal_error(*__sceNetGlueErrnoLoc(failed));
    }
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD4B00.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SIO_socket_nbio: not supported on this platform; reports the error.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4B00.c.
   Words: error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the
   function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number).
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Stand-in for switching a network connection's waiting off: this build has no such step, so it notes an error. Out:
   0.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD4B00.c func_00BD4B00
s32 SIO_socket_nbio(void) {
    /* Error report 16/109/14 (network lines): not supported in this build. */
    ERR_put_error(0x10, 0x6D, 0xE, 0, 0);
    return 0;
}

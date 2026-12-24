// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD4B00.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   SIO_socket_nbio: not supported on this platform; reports the error.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD4B00.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

M2C_UNK ERR_put_error(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

/* Stand-in for switching a network connection's waiting off: this build has no such step, so it notes an error. Out:
   0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD4B00.c func_00BD4B00
s32 SIO_socket_nbio(void) {
    ERR_put_error(0x10, 0x6D, 0xE, 0, 0);
    return 0;
}

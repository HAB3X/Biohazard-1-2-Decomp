// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC8218.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl2_get_client_method: the SSL 2 client method for version 2.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC8218.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/types_5.h"

extern s32 SSLv2_client_method(void);

/* Gives the SSL 2 client table for version 2, nothing for other versions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC8218.c func_00BC8218
s32 ssl2_get_client_method(s32 version) {
    if (version == 2) {
        return SSLv2_client_method();
    }
    return 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC1030.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_rand_entropy_count: asks the generator's control call for its reseed count (operation 3); 0 when it has none.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/byte_source.h"

/* Asks a source of random bytes how much real unpredictability it has taken in so far.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC1030.c func_00BC1030
s32 R_rand_entropy_count(HttpsByteSource *source, s64 *out) {
    s64 value;
    s32 result = 0;

    if (!source || !source->control) {
        value = 0;
    } else {
        result = source->control(source, 3, &value);
    }
    if (out) {
        *out = value;
    }
    return result;
}

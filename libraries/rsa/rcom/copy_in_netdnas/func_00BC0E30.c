// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BC0E30.c */
/* netdnas: passes seed bytes to a random generator; -1 without one.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/byte_source.h"

/* likely: R_rand_seed (high; same instructions as nethttp's R_rand_seed; name held: already a symbol of the game) */
/* Stirs bytes into a source of random bytes, through its own function. Out: its answer, or -1 when there is no
   source.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0E30.c func_00BC0E30
s32 func_006F0DE8(HttpsByteSource *source, const void *buffer, u32 size) {
    if (!source || !source->update) {
        return -1;
    }
    return source->update(source, buffer, size);
}

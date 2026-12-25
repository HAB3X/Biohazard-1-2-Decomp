// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BC0E30.c */
/* netdnas: adds seed bytes to a random-byte maker. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/byte_source.h"

/* Adds seed bytes (unpredictable bytes such as clock readings, which make the output harder to guess) to a random-byte
   maker, through the maker's own routine. Out: what that routine gives back, or -1 when there is no maker or it has no
   such routine. Probably SSL-C's R_rand_seed (SSL-C is RSA's secure-connection library): its instructions are the same
   as the routine of that name in NETHTTP.BIN, the game's secure web program. It keeps its address name because the
   game's symbol list already gives that name to the NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0E30.c func_00BC0E30
s32 func_006F0DE8(HttpsByteSource *source, const void *buffer, u32 size) {
    if (!source || !source->update) {
        return -1;
    }
    return source->update(source, buffer, size);
}

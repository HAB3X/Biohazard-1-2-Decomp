// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BC0DC8.c */
/* netdnas: chooses the library's random-byte maker. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared donor headers' names for what this file uses; a comment gives the likely name */
#define func_00BC0F80 func_006F0F38
#define func_00BC1088 func_006F1040

#include "http/byte_source.h"

/* Makes a given random-byte maker (a record of routines that make random bytes) the one the library uses: shuts down
   the one in use, then copies the new one's record over it. Out: 0. Probably SSL-C's R_rand_set_default (SSL-C is RSA's
   secure-connection library): its instructions are the same as the routine of that name in NETHTTP.BIN, the game's
   secure web program. It keeps its address name because the game's symbol list already gives that name to the
   NETHTTP.BIN copy.
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0DC8.c func_00BC0DC8
s32 func_006F0D80(const HttpsByteSource *source) {
    HttpsByteSource *current = func_006F1040();
    func_006F0F38(current);
    *current = *source;
    return 0;
}

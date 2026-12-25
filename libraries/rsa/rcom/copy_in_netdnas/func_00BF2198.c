// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > func_00BF2198.c */
/* netdnas: works out how many pieces a big number uses. The words these comments use are explained in
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/netdnas_bsafe.h"

/* Sets how many pieces a big number uses: from the given piece downwards it skips pieces that are 0, and the count runs
   up to the highest piece that is not 0 (at least one piece). A big number is one too long for the processor, kept as a
   row of 8-byte pieces (64 bits each), lowest piece first, with a count of the pieces in use. Out: 0.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check (Sony's online disc check, run before the game goes online).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BF2198.c func_00BF2198
s32 CMP_RecomputeLength(s32 top, CMPInt *x) {
    while (!x->value[top] && top > 0) {
        --top;
    }
    x->length = top + 1;
    return 0;
}

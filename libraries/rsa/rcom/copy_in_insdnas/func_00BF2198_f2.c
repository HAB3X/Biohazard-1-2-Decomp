// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > func_00BF2198_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's CMP_RecomputeLength (cmp_shl.c has the
   library's), a step of the big-number code. The DNAS check (Sony's disc and network check, run before File 2 goes
   online) uses it inside the RSA sums; the player sees only the check's progress. File 2's copy of netdnas's code;
   the matching C came from Pro Evolution Soccer 6's decomp (the // src: tag). Words such as big number and piece are
   explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/netdnas_bsafe.h"

/* Sets a big number's length by trimming zero pieces from a given place downwards, keeping at least one. Out: 0.
   Runs during the DNAS check, after most big-number sums. Probably RSA's CMP_RecomputeLength: netdnas's copy has
   that name, and the same C builds these bytes.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BF2198.c func_00BF2198
s32 func_006C1C58(s32 top, CMPInt *x) {
    while (!x->value[top] && top > 0) {
        --top;
    }
    x->length = top + 1;
    return 0;
}

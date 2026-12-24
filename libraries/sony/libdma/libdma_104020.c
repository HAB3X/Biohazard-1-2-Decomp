// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma_104020.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_104020.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_004E1DB8 sceDmaCurrentEnv

typedef struct { int w[5]; } S4020;
extern S4020 D_004E1DB8;

/* Gives a copy of the fast memory copiers' general settings now in use. In and out: `d`, where to put them.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104020.c sceDmaGetEnv
S4020* sceDmaGetEnv(S4020* d) {
    *d = D_004E1DB8;
    return d;
}

#include "libgcc/types_7.h"


/* Sets the "stall address": the point in memory a copy must not pass. It is used when one channel reads what another
   is still writing. In: `a0`, the new address. Out: the old one.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104020.c sceDmaPutStallAddr
int sceDmaPutStallAddr(int a0) {
    int tmp0;

    tmp0 = *(int*)(char*)268492896;
    *(int*)((char*)268492896) = a0;
    return tmp0;
}


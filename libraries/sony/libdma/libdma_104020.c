// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma_104020.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_104020.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

typedef struct { int w[5]; } S4020;
extern S4020 sceDmaCurrentEnv;

/* Gives a copy of the fast memory copiers' general settings now in use. In and out: `d`, where to put them.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_104020.c sceDmaGetEnv
S4020* sceDmaGetEnv(S4020* d) {
    *d = sceDmaCurrentEnv;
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

    /* 268492896 is 0x1000E060, the DMA controller's stall address: keep the old one, write the new one. */
    tmp0 = *(int*)(char*)268492896;
    *(int*)((char*)268492896) = a0;
    return tmp0;
}


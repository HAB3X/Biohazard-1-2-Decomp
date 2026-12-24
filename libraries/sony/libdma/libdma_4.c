// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma_4.c */
/* main: Sony and C runtime library code (libgraph).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

/* merge_units: end libgraph_104380 */

/* merge_units: begin libgraph_104418 */
/*
 * Matched functions (byte-identical with the retail executable).
 * Original translation unit not identified yet; functions are named by address
 * until real names are known.
   Games: Both games.
   Versions: Japanese. */
/* Puts back a channel's control value, which starts its copy again after sceDmaPause. In: `a0`, the channel; `a1`, the
   control value. Out: 1 when the channel was running just before, 0 when not.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_4.c sceDmaRestart
int sceDmaRestart(int a0, int a1) {
    int tmp0;

    tmp0 = *(int*)(char*)a0;
    *(int*)((char*)a0) = a1;
    return (((unsigned int)(tmp0) >> 8) & 1);
}

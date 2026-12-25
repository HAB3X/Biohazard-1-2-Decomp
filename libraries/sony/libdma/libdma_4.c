// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma_4.c */
/* Sony's DMA library (libdma): sceDmaRestart. DMA is the hardware that copies blocks of memory, such as drawing
   commands, on its own while the main processor carries on; each kind of copy has its own channel.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libgcc/types_7.h"

/* Puts back a channel's control value, which starts its copy again after sceDmaPause. In: `a0`, the channel; `a1`, the
   control value. Out: 1 when the channel was running just before, 0 when not.
   No code in the game calls it; it comes with the library.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_4.c sceDmaRestart
int sceDmaRestart(int a0, int a1) {
    int tmp0;

    /* Keep the old control value, then write the new one. */
    tmp0 = *(int*)(char*)a0;
    *(int*)((char*)a0) = a1;
    /* Bit 8 of the old control value (one on-off value inside the number) is the channel's "running" switch. */
    return (((unsigned int)(tmp0) >> 8) & 1);
}

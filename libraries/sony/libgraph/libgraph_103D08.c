// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libgraph > libgraph_103D08.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgraph/libgraph_103D08.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */


/* Fills a block of memory with zeros, one byte at a time. sceDmaReset uses it to blank a settings record. In:
   `arg0`, the block; `arg1`, how many bytes. Inside, `var_a0` walks along the block and `var_v0` counts the bytes
   left.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_103D08.c memclr
void memclr(signed char *arg0, int arg1)  {
    int var_v0;
    signed char *var_a0;

    var_a0 = arg0;
    var_v0 = arg1 - 1;
    if (arg1 != 0) {
        do {
            *var_a0 = 0;
            var_v0 -= 1;
            var_a0 += 1;
        } while (var_v0 != -1);
    }
}

#include "libgcc/types_7.h"

extern const unsigned int dch[10];

/* Gives the hardware address of one of the console's ten fast memory copiers (DMA channels). In: the channel's number,
   0 to 9. Out: its address, or 0 for a number out of range. The game's start-up (init_iop_and_graphics_hardware) and
   CRI's movie player (MWDMA_WaitEnd and others) use it.
   Name: Sony's, from Syphon Filter's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgraph/libgraph_103D08.c sceDmaGetChan
int sceDmaGetChan(unsigned int arg0)  {
    if (arg0 < 10) {
        return ((int*)dch)[arg0];
    }
    return 0;
}

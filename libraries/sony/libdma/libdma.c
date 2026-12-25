// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > sony > libdma > libdma.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libdma/libdma.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libdma_2.h"
#include "sdk/libkernl.h"

// src: DW4 src/sony/libdma/libdma.c memclr
void memclr(char *p, int size) __asm__("bzero");

/* Fills a block of memory with zeros, one byte at a time. sceDmaReset uses it to blank a settings record. In: the
   block, and how many bytes.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
void memclr(char *p, int size)  {
    int n = size - 1;

    if (size != 0) {
        do {
            *p = 0;
            n--;
            p++;
        } while (n != -1);
    }
}

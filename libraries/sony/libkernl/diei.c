// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > diei.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/diei.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

#define SR_EIE 0x10000

/* Switches interrupts off (an interrupt is the hardware breaking in on the program to run a handler). Code does this
   around steps that must not be broken into. Out: 1 when interrupts were on before, so the caller knows whether to
   switch them back on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/diei.c DIntr
int DIntr(void)  {
    u_int eie;
    u_int stat;
    __asm__("mfc0 %0, $12" : "=r"(eie));
    eie &= SR_EIE;
    if (eie) {
        do {
            __asm__ volatile(".p2align 3\n"
                             "di\n"
                             "sync.p\n"
                             "mfc0 %0, $12" : "=r"(stat));
        } while (stat & SR_EIE);
    }
    return eie != 0;
}

// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > diei.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, CC0; its author also gave permission): src/sony/libkernl/diei.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

/* The processor's status word (read with the mfc0 instruction) has this bit on while interruptions are allowed. */
#define SR_EIE 0x10000

/* Switches interruptions off. An interruption is hardware breaking in on the program ("the disc has finished", "time
   is up"). Code calls this before a few steps that must not be broken into, and EIntr after them. It runs thousands of
   times a second all through the game.
   Out: 1 when interruptions were allowed before, 0 when they were already off. The caller uses it to decide whether to
   call EIntr.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/diei.c DIntr
int DIntr(void)  {
    u_int eie;
    u_int stat;
    /* Step 1. Read whether interruptions are allowed right now. */
    __asm__("mfc0 %0, $12" : "=r"(eie));
    eie &= SR_EIE;
    /* Step 2. If they are, switch them off, and check until they really are off. */
    if (eie) {
        do {
            __asm__ volatile(".p2align 3\n"
                             "di\n"
                             "sync.p\n"
                             "mfc0 %0, $12" : "=r"(stat));
        } while (stat & SR_EIE);
    }
    /* Step 3. Say whether they were allowed. */
    return eie != 0;
}

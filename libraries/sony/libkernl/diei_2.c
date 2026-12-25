// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > diei_2.c */
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/diei.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel_4.h"
/* EI: the processor's "allow interruptions" instruction, written as its number. MFC0_STATUS reads the processor's
   status setting. SR_EIE is its "interruptions allowed" switch (the name diei.c uses too). */
#define EI() __asm__ __volatile__(".word 0x42000038" : : : "memory")
#define MFC0_STATUS(dst) __asm__ __volatile__("mfc0 %0, $12" : "=r"(dst))
#define SR_EIE 0x10000

/* Switches interruptions back on after DIntr switched them off. Out: 1 when they were already on, 0 when this call
   switched them on.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: ICO sce/libkernl/diei.c EIntr
int EIntr(void)  {
    int eie;
    /* Step 1. Read whether interruptions are allowed right now. */
    MFC0_STATUS(eie);
    eie &= SR_EIE;
    /* Step 2. Allow them. */
    EI();
    return eie != 0;
}

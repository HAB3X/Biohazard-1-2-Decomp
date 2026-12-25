// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libipu > libipu_1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libipu/libipu.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define setD4_CHCR setD4_CHCR_IpuInit
#include "sdk/libipu.h"
#include "sdk/libkernl.h"
#define D4_CHCR (*(volatile unsigned int *)0x1000b400)
#define D_ENABLER (*(volatile unsigned int *)0x1000f520)
#define D_ENABLEW (*(volatile unsigned int *)0x1000f590)
#define D_ENABLE_CPND 0x10000

/* Sets the control value of the data channel that feeds packed movie data into the movie chip. All copying is held for
   a moment and interruptions are off while it is changed. In: `chcr`, the new value. sceIpuInit (ipu_init.c) calls it
   when the movie chip starts, before a movie plays.
   Name: Sony's setD4_CHCR, from Monster Hunter's symbol list. Sony's library has a private copy of it in each of its
   parts, and the movie library has a third (sfmpvps2.c, which holds the plain name), so the symbol lists call this
   copy, the one beside sceIpuInit, setD4_CHCR_IpuInit.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libipu/libipu.c setD4_CHCR
void setD4_CHCR(unsigned int chcr)  {
    int intr = DIntr();

    D_ENABLEW = D_ENABLER | D_ENABLE_CPND;
    D4_CHCR = chcr;
    D_ENABLEW = D_ENABLER & ~D_ENABLE_CPND;
    if (intr) EIntr();
}

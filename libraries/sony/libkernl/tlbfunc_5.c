// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > tlbfunc_5.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libkernl/tlbfunc.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl.h"

typedef unsigned int u_int;

/* Looks up which entry of the processor's memory map (the table of which addresses lead to real memory) covers an
   address. The form for use inside an interruption handler (code that runs the moment hardware breaks in). One
   built-in request (Sony's number -88), written in the processor's own instructions. In: `hi`, the address; the other
   three, where to put the entry's parts.
   No code in either game calls it.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libkernl/tlbfunc.c iProbeTLBEntry
int iProbeTLBEntry(u_int hi, u_int *pagemask, u_int *lo0, u_int *lo1)  {
    __asm__("li $3, -88\n\tsyscall");
}

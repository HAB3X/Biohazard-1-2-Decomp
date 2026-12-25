// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr_scan.c */
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel_4.h"
#include "sdk/libkernl/eeregs.h"
#include "sdk/libkernl/libkernl_internal_2.h"

/* Asks the console's built-in program for the routine behind one of its numbered requests. In: `num`, the request's
   number. Out: the routine's address. InitTLBFunctions calls it at start-up.
   It is written in the processor's own instructions: put the request's number in a fixed place (91 is Sony's number
   for this request), then ask. The C has no return line: the built-in program leaves the answer where the caller
   reads it.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c GetEntryAddress
int GetEntryAddress(int num)  {
    __asm__ __volatile__("addiu $3, $0, 91\n\tsyscall 0" : : : "$3", "memory");
}

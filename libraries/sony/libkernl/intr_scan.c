// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr_scan.c */
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */

#include "sdk/libkernl/libkernl_internal.h"

/* Asks the console's built-in program for the routine behind one of its numbered requests. In: `num`, the request's
   number. Out: the routine's address. InitTLBFunctions calls it at start-up.
   It is written in the processor's own instructions: put the request's number in a fixed place (91 is Sony's number
   for this request), then ask. The C has no return line: the built-in program leaves the answer where the caller
   reads it.
   Name: Sony's, from Capcom Fighting Evolution's symbol list. */
// src: ICO sce/libkernl/intr.c GetEntryAddress
int GetEntryAddress(int num)  {
    __asm__ __volatile__("addiu $3, $0, 91\n\tsyscall 0" : : : "$3", "memory");
}

// cc: ee-gcc2.9-991111-01 -O2 -G0
/* BOTH GAMES | libraries > sony > libkernl > intr_5.c */
/* From ICO's decomp (nathanialf/ico, MIT; its licence is in LICENSE beside this file): sce/libkernl/intr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "sdk/libkernl/eekernel_4.h"
#include "sdk/libkernl/eeregs.h"
#include "sdk/libkernl/libkernl_internal_2.h"

/* Asks the console's built-in program to put a routine in its table of numbered requests (system call 116, Sony's
   SetSyscall). In: `num`, the request's number; `addr`, the routine. InitTLBFunctions calls it at start-up (this is
   the copy of the address-table part; the other parts have their own copies, setup_void_2 and on).
   It is written in assembly (the processor's own instructions), because a system call is one instruction: put the
   call's number, 116, in register 3, then "syscall". `num` and `addr` are not named in it: they are already in the
   processor's first two argument registers, where the built-in program reads them.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: ICO sce/libkernl/intr.c setup
void setup(int num, int addr)  {
    __asm__ __volatile__("addiu $3, $0, 116\n\tsyscall 0" : : : "$3", "memory");
}

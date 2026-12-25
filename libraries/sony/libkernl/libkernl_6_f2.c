// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* FILE 2 ONLY | libraries > sony > libkernl > libkernl_6_f2.c */
/* From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission): src/dds1/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define TerminateLibrary func_001723E0
#define libc_2DBAC0 func_00174538
#include "sdk/sif_rpc.h"

void Exit(s32 status) __asm__("sfply_ExecOneSub");

void TerminateLibrary(s32 status);

extern void libc_2DBAC0(s32 status);

/* Ends the program and returns to the console's own start screen. In: `status`, a number saying how it ended.
   Games: File 2 only.
   Versions: Japanese. */
// src: DDS src/dds1/sdk/libkernl.c Exit
void Exit(s32 status)  {
    TerminateLibrary(status);
    libc_2DBAC0(status);
}

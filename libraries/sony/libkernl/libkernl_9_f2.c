// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* FILE 2 ONLY | libraries > sony > libkernl > libkernl_9_f2.c */
/* From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission): src/dds1/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define Exit set_htci_and_dvci_debug_level
#define TerminateLibrary func_0013C7F0
#define libc_2DBAC0 func_00139CF8
#include "sdk/sif_rpc.h"

void TerminateLibrary(s32 status);

extern void libc_2DBAC0(s32 status);

/* File 2's copy of set_htci_and_dvci_debug_level: sets how much the developer's-computer files and the disc files
   print for developers (htCiSetOutputDebugLevel, then dvCiSetOutputDebugLevel, both given `status`, the level). The
   file set-up code (file_systems.c) calls it with 2 once the disc's file reader is running. A player never sees it.
   Code note: the C keeps Digital Devil Saga's Exit, whose code has the same shape (two calls with the same value);
   the define lines at the top link it as set_htci_and_dvci_debug_level. It does not end the program.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
// src: DDS src/dds1/sdk/libkernl.c Exit
void Exit(s32 status)  {
    /* The developer's-computer files' level (htCiSetOutputDebugLevel), then the disc files'
       (dvCiSetOutputDebugLevel). */
    TerminateLibrary(status);
    libc_2DBAC0(status);
}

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

/* File 2's copy of CRI's film player step sfply_ExecOneSub: the middle of a film player's round. It runs the stage
   that moves film data along (sfply_TrExecServer) and then the part that looks after jumping about in the film
   (SFSEE_ExecServer), both with the same input (`status` here is the player's record). sfply_ExecOne calls it each
   round while a film plays.
   Code note: the C keeps Digital Devil Saga's Exit, whose code has the same shape (two calls with the same value);
   the define lines at the top and the __asm__ line link it as sfply_ExecOneSub. It does not end the program.
   Name: CRI's sfply_ExecOneSub, from Monster Hunter's symbol list; the C name is the shape donor's.
   Games: File 2 only.
   Versions: Japanese. */
// src: DDS src/dds1/sdk/libkernl.c Exit
void Exit(s32 status)  {
    /* The film data stage (sfply_TrExecServer), then the jumping-about part (SFSEE_ExecServer). */
    TerminateLibrary(status);
    libc_2DBAC0(status);
}

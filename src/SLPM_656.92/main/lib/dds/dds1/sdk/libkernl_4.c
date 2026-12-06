// cc: ee-gcc2.96 -O2 -G0 -DSKIP_ASM
/* From Digital Devil Saga's decomp (Megami-Decomps/dds-decomp, used with the owner's permission): src/dds1/sdk/libkernl.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#define Exit set_both_htci_and_dvci_diagnostic_verbosity_words
#define TerminateLibrary func_0013C7F0
#define libc_2DBAC0 func_00139CF8
#include "dds/common.h"
#include "dds/newlib_stat.h"
#include "dds/sdk_libgcc.h"
#include "dds/ps2asm.h"
#include "dds/sif_rpc.h"
#include "dds/ps2asm.h"

extern void Exit(s32 status);

#undef TTY_CALLBACK_WORD
#include "dds/sdk_libkernl.h"

void TerminateLibrary(void);

extern void libc_2DBAC0(s32 status);

// src: DDS src/dds1/sdk/libkernl.c Exit
void Exit(s32 status)  {
    TerminateLibrary();
    libc_2DBAC0(status);
}

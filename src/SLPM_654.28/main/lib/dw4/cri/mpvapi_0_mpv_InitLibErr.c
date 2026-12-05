// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define mpv_ResetErr scePrintf
#define mpv_err_global D_0021F5E0
#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

extern MpvErrObj mpv_err_global;

// src: DW4 src/cri/mpvapi.c mpv_InitLibErr
void mpv_InitLibErr(void) __asm__("PS2RNA_ClearOverflow");

void mpv_InitLibErr(void)  {
    mpv_ResetErr(&mpv_err_global);
}

void mpv_ResetErr(MpvErrObj *err);

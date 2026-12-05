// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpsdmx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mps.h"
#include "dw4/cri/mpsbits.h"

/* matching construct: hand search — int return type with no return value (implicit-int style); with void
   the epilogue restores are scheduled differently */
// src: DW4 src/cri/mpsdmx.c MPS_SetPesSw
int MPS_SetPesSw(MpsHn *mps, int sw)  {
    if (MPSLIB_CheckHn(mps) != 0) {
        MPSLIB_SetErr(0, 0xFF020302);
        return;
    }
    mps->pesSw = sw;
}

// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/adxstm.h"
#include "dw4/cri/cri_mwsfd.h"

// src: DW4 src/cri/mwstm.c MWSTM_SetFileRange
void MWSTM_SetFileRange(AdxStmObj *stm, char *fname, void *dir, int ofst, int nsct)  {
    ADXSTM_ReleaseFileNw(stm);
    ADXSTM_BindFileNw(stm, fname, dir, ofst, nsct);
    ADXSTM_SetEos(stm, nsct);
}

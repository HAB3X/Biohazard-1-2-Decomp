// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwstm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define ADXSTM_ReleaseFileNw dvCiSetOutputDebugLevel
#define ADXSTM_StopNw htCiSetOutputDebugLevel
#define MWSTM_ReqStop set_both_htci_and_dvci_diagnostic_verbosity_words
#include "dw4/cri/adxstm.h"
#include "dw4/cri/cri_mwsfd.h"

// src: DW4 src/cri/mwstm.c MWSTM_ReqStop
void MWSTM_ReqStop(AdxStmObj *stm)  {
    ADXSTM_StopNw(stm);
    ADXSTM_ReleaseFileNw(stm);
}

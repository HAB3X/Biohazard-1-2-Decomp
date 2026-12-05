// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxstm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxstm.h"
#include "dw4/string.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/cri_srd.h"
#include "dw4/cri/sj.h"

// src: DW4 src/cri/adxstm.c ADXSTM_Seek
int ADXSTM_Seek(AdxStmObj *stm, int pos)  {
    int size = stm->fsctsz; /* Outbreak's: the file size in bytes */

    stm->curpos = pos;
    if (size < pos * 2048) {
        stm->curpos = size / 2048 + (size - size / 2048 * 2048 > 0);
    }
    return stm->curpos;
}

/* A negative sector puts the end of the stream at the end of the file. */
// src: DW4 src/cri/adxstm.c ADXSTM_SetEos
void ADXSTM_SetEos(AdxStmObj *stm, int eos)  {
    int size;

    if (eos >= 0) {
        stm->eos = eos;
        return;
    }
    /* Outbreak's keeps the file size in bytes there: the sectors, rounded up */
    size = stm->fsctsz;
    stm->eos = size / 2048 + (size - size / 2048 * 2048 > 0);
}

// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxfssvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define adxt_fssvr_step adxt_fssvr_enter_cnt
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/cri_srd.h"

extern int adxt_fssvr_step;

void ADXT_ExecFsSvr(void);

void ADXT_ExecFsServer(void);


/* Whether a file-system server pass is running. The step word guards the pass against re-entry from the
 * file-system thread and from the main thread's blocking stream calls, so it is read through a volatile
 * access. */
// src: DW4 src/cri/adxfssvr.c ADXT_IsActiveFsSvr
int ADXT_IsActiveFsSvr(void) {
    return *(volatile int *)&adxt_fssvr_step != 0;
}

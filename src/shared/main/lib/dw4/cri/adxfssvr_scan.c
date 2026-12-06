// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxfssvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define ADXT_ExecFsSvr func_00129D60
#ifdef VERSION_F2   /* File 2's names for these */
#define func_00129D60 ADXT_ExecFsSvr
#endif
#include "dw4/cri/adxstm_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/cri_cvfs.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/cri_srd.h"

void ADXT_ExecFsSvr(void);

// src: DW4 src/cri/adxfssvr.c ADXT_ExecFsServer
void ADXT_ExecFsServer(void)  {
    ADXT_ExecFsSvr();
}

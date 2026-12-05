// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdtst.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address. Everything else of the file is a
   declaration here. */

#define SFDEB_InitTst func_001780E8
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

extern int sftst_debout_siz;

extern char *sftst_debout_buf;

// src: DW4 src/cri/sfdtst.c SFTST_SetTstFlg
void SFTST_SetTstFlg(SfdTst *tst, int value)  {
    tst->tstflg = value;
}

// src: DW4 src/cri/sfdtst.c SFDEB_InitTst
void SFDEB_InitTst(char *buf, int size)  {
    sftst_debout_buf = buf;
    sftst_debout_siz = size;
}

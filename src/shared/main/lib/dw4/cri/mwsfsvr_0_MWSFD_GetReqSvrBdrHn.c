// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/svm.h"
#include "dw4/newlib/newlib_stdio.h"

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

// src: DW4 src/cri/mwsfsvr.c MWSFD_GetReqSvrBdrHn
int MWSFD_GetReqSvrBdrHn(MwsfdPly *ply) __asm__("MWSFSVR_GetHnMwplySvrFlg");

int MWSFD_GetReqSvrBdrHn(MwsfdPly *ply)  {
    return ply->waitingSvr;
}

void MWSFSVR_SetHnMwplySvrFlg(MwsfdPly *ply, int sw) {
    *(int *)((char *)ply + 0x60) = sw;
}

/* The asm's MWSFD_GetReqSvrBdrHn: the word at +0x5C (the name above is the donor's for another address). */
int mwsfsvr_Word5C(MwsfdPly *ply) __asm__("MWSFD_GetReqSvrBdrHn");

int mwsfsvr_Word5C(MwsfdPly *ply) {
    return *(int *)((char *)ply + 0x5C);
}

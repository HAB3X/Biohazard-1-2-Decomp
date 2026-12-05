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

void MWSFSVM_Error(const char *format, ...);

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

extern char D_002221F0[];

// src: DW4 src/cri/mwsfsvr.c MWSFSVR_IsSvrBdrHndl
int MWSFSVR_IsSvrBdrHndl(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002221F0 /* "E2011101: MWSFSVR_IsSvrBdrHndl: handle is invalid." */);
        return 0;
    }
    return MWSFSVR_GetHnMwplySvrFlg(ply) != 1;
}

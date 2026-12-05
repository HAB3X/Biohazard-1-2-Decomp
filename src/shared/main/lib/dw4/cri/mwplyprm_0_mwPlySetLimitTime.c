// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#define SFD_COND_LIMIT_TIME 54

void MWSFD_SetCond(MwsfdPly *ply, int param, int value);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

/* the limit is given in seconds and kept in milliseconds */
extern char D_00221168[];

// src: DW4 src/cri/mwplyprm.c mwPlySetLimitTime
void mwPlySetLimitTime(MwsfdPly *ply, int sec)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221168 /* "E1122625: mwPlySetLimitTime: handle is invalid." */);
        return;
    }
    MWSFD_SetCond(ply, SFD_COND_LIMIT_TIME, sec * 1000);
}

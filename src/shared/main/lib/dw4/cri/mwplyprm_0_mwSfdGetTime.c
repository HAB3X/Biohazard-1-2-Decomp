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

int MWSFD_IsEnableHndl(MwsfdPly *ply);

/* The time is count/unit seconds; an invalid handle, a failed read or a negative count read 0/1. */
extern char D_002212E0[];

extern char D_00221310[];

// src: DW4 src/cri/mwplyprm.c mwSfdGetTime
void mwSfdGetTime(MwsfdPly *ply, int *count, int *unit)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002212E0 /* "E1122603 mwSfdGetTime; handle is invalid." */);
        *count = 0;
        *unit = 1;
        return;
    }
    if (SFD_GetTime(ply->sfd, count, unit) != 0) {
        MWSFLIB_SetErrCode(-309);
        MWSFSVM_Error(D_00221310 /* "E2006 mwSfdGetTime; can't get time" */);
        *count = 0;
        *unit = 1;
    }
    if (*count < 0) {
        *count = 0;
        *unit = 1;
    }
}

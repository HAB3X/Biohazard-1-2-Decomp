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

int mwPlyGetNumSkipDec(MwsfdPly *ply);

extern char D_00220FB8[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetNumDropFrm
int mwPlyGetNumDropFrm(MwsfdPly *ply)  {
    int numSkipDec;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00220FB8 /* "E202232: mwPlyGetNumDropFrm: handle is invalid." */);
        return 0;
    }
    numSkipDec = mwPlyGetNumSkipDec(ply);
    return numSkipDec + mwPlyGetNumSkipDisp(ply);
}

int mwPlyGetNumSkipDec(MwsfdPly *ply);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

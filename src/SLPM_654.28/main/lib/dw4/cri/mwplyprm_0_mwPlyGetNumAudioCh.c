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

void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);

extern char D_002210A8[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetNumAudioCh
int mwPlyGetNumAudioCh(MwsfdPly *ply)  {
    SfdMvInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002210A8 /* "E2080801 mwPlyGetNumAudioCh: handle is invalid." */);
        return -1;
    }
    MWSFD_GetMvInf(ply, &inf);
    return inf.audioBound;
}

void MWSFD_GetMvInf(MwsfdPly *ply, SfdMvInf *inf);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

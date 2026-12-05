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
#define SFD_COND_EMPTY_BPIC_SKIP 7

void *mwPlyGetSfdHn(MwsfdPly *ply);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

extern char D_00221430[];

// src: DW4 src/cri/mwplyprm.c mwPlySetEmptyBpicSkip
void mwPlySetEmptyBpicSkip(MwsfdPly *ply, int mode)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221430 /* "E1122627: mwPlySetEmptyBpicSkip: handle is invalid." */);
        return;
    }
    SFD_SetCond(mwPlyGetSfdHn(ply), SFD_COND_EMPTY_BPIC_SKIP, mode != 1);
}

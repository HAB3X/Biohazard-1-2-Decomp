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
#define SFD_COND_SYNC_MODE 15

// src: DW4 src/cri/mwplyprm.c mwPlySetAsync
void mwPlySetAsync(MwsfdPly *ply, int on)  {
    void *sfd = ply->sfd;

    if (on == 0) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 0);
        return;
    }
    if (ply->cre.type == 1) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 2);
        return;
    }
    SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 1);
}

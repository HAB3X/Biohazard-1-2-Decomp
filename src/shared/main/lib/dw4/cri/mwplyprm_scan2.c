// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

/* Outbreak's sets the condition itself */
extern char D_00221020[];

// src: DW4 src/cri/mwplyprm.c mwPlySetBpicSkip
void mwPlySetBpicSkip(MwsfdPly *ply, int mode)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221020 /* "E1122628: mwPlySetBpicSkip mwPlySetPpicSkip: handle is invalid." */);
        return;
    }
    SFD_SetCond(ply->sfd, 4, mode != 1);
}

int MWSFD_IsEnableHndl(MwsfdPly *ply);

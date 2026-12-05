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

int MWSFD_IsEnableHndl(MwsfdPly *ply);

// src: DW4 src/cri/mwplyprm.c mwPlySetFastHalfpel
void mwPlySetFastHalfpel(MwsfdPly *ply, int value)  {
    SFD_SetMpvCond(ply->sfd, 3, value); /* Outbreak's doesn't check the handle */
}

extern char D_00221338[];

// src: DW4 src/cri/mwplyprm.c mwSfdSetOutVol
void mwSfdSetOutVol(MwsfdPly *ply, int vol)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221338 /* "E1122605 mwSfdSetOutVol: handle is invalid." */);
        return;
    }
    MWSFRNA_SetOutVol(ply, vol); /* Outbreak's stream starter keeps no volume */
}

// src: DW4 src/cri/mwplyprm.c mwPlySetIpicOnly
void mwPlySetIpicOnly(MwsfdPly *ply, int on)  {
    void *sfd = ply->sfd; /* Outbreak's doesn't check the handle */

    if (on == 1) {
        SFD_SetMpvCond(sfd, 4, 1);
        return;
    }
    SFD_SetMpvCond(sfd, 4, 0);
}

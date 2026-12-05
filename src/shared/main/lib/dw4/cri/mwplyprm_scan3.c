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
#define SFD_COND_SYNC_MODE 15
#define MWSFD_SYNC_NONE 0
#define MWSFD_SYNC_VSYNC 1
#define MWSFD_SYNC_AUDIO 2

int MWSFD_IsEnableHndl(MwsfdPly *ply);

// src: DW4 src/cri/mwplyprm.c MWSFD_GetSfxHn
void *MWSFD_GetSfxHn(MwsfdPly *ply)  {
    return ply->sfx;
}

extern char D_002211C0[];

// src: DW4 src/cri/mwplyprm.c mwPlySetSyncMode
void mwPlySetSyncMode(MwsfdPly *ply, int mode)  {
    void *sfd;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002211C0 /* "E1122626: mwPlySetSyncMode: handle is invalid." */);
        return;
    }
    sfd = ply->sfd;
    if (mode == MWSFD_SYNC_NONE) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 0);
        return;
    }
    if (mode == MWSFD_SYNC_VSYNC) {
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 1);
        return;
    }
    if (mode == MWSFD_SYNC_AUDIO) {
        if (ply->cre.type == 1) {
            SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 2);
            return;
        }
        SFD_SetCond(sfd, SFD_COND_SYNC_MODE, 1);
        return;
    } /* Outbreak's has no external sync */
}

// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sfh.h"
#include "dw4/cri/sfmpv.h"
#include "dw4/string.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sud.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"

int MWSFD_GetFrmSync(MwsfdPly *ply);

// src: DW4 src/cri/mwsffrm.c MWSFD_GetFrmSync
int MWSFD_GetFrmSync(MwsfdPly *ply)  {
    return ply->frmSync;
}

void MWSFTAG_UpdateTagInf(MwsfdPly *ply);

/* Reads the tag information again when the frame starts a later concatenated file. */
void mwsffrm_CheckAinf(MwsfdPly *ply, SfdFrameInfo *frm) {
    if (ply->usrBuf.concatCnt < frm->concat_cnt) {
        MWSFTAG_UpdateTagInf(ply);
    }
    ply->usrBuf.concatCnt = frm->concat_cnt;
}

void mwsffrm_CheckColAdjByFrm(MwsfdPly *ply) {
    int use = MWSFD_IsEnablePicUsr(ply);

    if (use == 1) {
        if (MWSFSFX_IsFrmCcs(ply) == use) {
            MWSFD_SetColAdj(ply, 1);
        } else {
            MWSFD_SetColAdj(ply, 0);
        }
    }
}

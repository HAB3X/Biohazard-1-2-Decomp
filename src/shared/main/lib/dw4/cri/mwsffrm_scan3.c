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

extern char D_002208D0[]; /* the invalid-handle message */
void mwsffrm_CheckColAdj(MwsfdPly *ply);
void mwsffrm_SaveFrmDetail(MwsfdPly *ply, void *frm);
void mwl_convFrmInfFromSFD(MwsfdPly *ply, void *frm, MwsfdFrm *out);
void mwsffrm_SavePicUsrDat(MwsfdPly *ply, void *frm);
void mwsffrm_CheckColAdjByFrm(MwsfdPly *ply);
int mwsffrm_DecideFrmType(MwsfdPly *ply, SfdFrameInfo *frm);
int mwPlyIsNextFrmReady(MwsfdPly *ply);

/* Hands out the frame to show now in *out (no buffer when there is none). Without frame sync, first drops up to
   the frame pool's size of frames that a later one has already overtaken. */
// src: DW4 src/cri/mwsffrm.c mwPlyGetCurFrm
void mwPlyGetCurFrm(MwsfdPly *ply, MwsfdFrm *out) {
    void *sfd;
    void *frm;
    int i;
    int skip;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002208D0);
        out->bufadr = 0;
        return;
    }
    sfd = mwPlyGetSfdHn(ply);
    SFD_GetFrm(sfd, &frm);
    if (frm != 0) {
        if (ply->frmSync == 0) {
            i = 0;
            skip = ply->cre.nfrmPoolWk;
            do {
                if (i >= skip) {
                    break;
                }
                i++;
                if (mwPlyIsNextFrmReady(ply) != 1) {
                    break;
                }
                SFD_RelFrm(sfd, frm);
                ply->numSkipDisp++;
                SFD_GetFrm(sfd, &frm);
            } while (1);
        }
        if (frm != 0) {
            mwsffrm_CheckColAdj(ply);
            ply->limit++;
            ply->curFrm = frm;
            mwsffrm_SaveFrmDetail(ply, frm);
            mwl_convFrmInfFromSFD(ply, frm, out);
            mwsffrm_SavePicUsrDat(ply, frm);
            mwsffrm_CheckAinf(ply, (SfdFrameInfo *)out);
            mwsffrm_CheckColAdjByFrm(ply);
            out->frmType = mwsffrm_DecideFrmType(ply, (SfdFrameInfo *)frm);
            return;
        }
    }
    out->bufadr = 0;
}

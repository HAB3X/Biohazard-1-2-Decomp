// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfcre.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mwply_vtbl mwsfd_if
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/sfmpv.h"

extern MwsfdPlyVtbl mwply_vtbl;

extern char E2053005_forgot_free[];

int mwsfcre_GetMallocCnt(MwsfdPly *ply);

void mwsfcre_AllFree(MwsfdPly *ply);

void MWSFCRE_DestroySfd(void *sfd);

/* releases everything a player holds and returns its entry to the table */
// src: DW4 src/cri/mwsfcre.c mwSfdDestroy
void mwSfdDestroy(MwsfdPly *ply)  {
    if (ply != 0) {
        mwSfdStopDec(ply);
        ply->used = 0;
        MWSFTAG_DestroyAinfSj(ply);
        if (ply->sfx != 0) {
            MWSFSFX_Destroy(ply->sfx);
        }
        if (ply->lsc != 0) {
            LSC_Destroy(ply->lsc);
        }
        if (ply->stm != 0) {
            MWSTM_Destroy(ply->stm);
        }
        if (ply->defSj != 0) {
            ply->defSj->vtbl->destroy(ply->defSj);
        }
        if (ply->memSj != 0) {
            ply->memSj->vtbl->destroy(ply->memSj);
        }
        if (ply->sfd != 0) {
            MWSFCRE_DestroySfd(ply->sfd);
        }
        MWSST_Destroy(&ply->sst);
        mwsfcre_AllFree(ply);
        if (mwsfcre_GetMallocCnt(ply) != 0) {
            MWSFSVM_Error(E2053005_forgot_free);
        }
        memset(ply, 0, sizeof(MwsfdPly));
        ply->used = 0;
        ply->vtbl = &mwply_vtbl;
    }
}

void mwsfcre_AllFree(MwsfdPly *ply);

int mwsfcre_GetMallocCnt(MwsfdPly *ply);

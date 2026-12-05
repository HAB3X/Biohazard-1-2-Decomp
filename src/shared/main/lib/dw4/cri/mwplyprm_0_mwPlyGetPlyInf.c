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

typedef struct MwsfdPlyInf {
    int drop_frm_cnt;
    int skip_dec_cnt;
    int skip_disp_cnt;
    int skip_emptyb_cnt;
    int no_supply_cnt;
} MwsfdPlyInf;

int mwPlyGetNumSkipDec(MwsfdPly *ply);

int mwPlyGetNumSkipEmptyB(MwsfdPly *ply);

void *mwPlyGetSfdHn(MwsfdPly *ply);

int mwPlyGetNumDropFrm(MwsfdPly *ply);

int mwPlyGetNumSkipDec(MwsfdPly *ply);

int MWSFD_IsEnableHndl(MwsfdPly *ply);

int mwPlyGetNumSkipEmptyB(MwsfdPly *ply);

extern char D_00221498[];

// src: DW4 src/cri/mwplyprm.c mwPlyGetPlyInf
void mwPlyGetPlyInf(MwsfdPly *ply, MwsfdPlyInf *out)  {
    SfdPlyInf inf;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221498 /* "E202191: mwPlyGetPlyInf: handle is invalid." */);
        return;
    }
    SFD_GetPlyInf(mwPlyGetSfdHn(ply), &inf);
    out->drop_frm_cnt = mwPlyGetNumDropFrm(ply);
    out->skip_dec_cnt = mwPlyGetNumSkipDec(ply);
    out->skip_disp_cnt = mwPlyGetNumSkipDisp(ply);
    out->skip_emptyb_cnt = mwPlyGetNumSkipEmptyB(ply);
    out->no_supply_cnt = inf.noSupply;
}

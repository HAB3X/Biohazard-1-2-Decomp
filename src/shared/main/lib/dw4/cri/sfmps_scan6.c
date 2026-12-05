// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define sfmps_ResetPrm sfmps_InitInf
#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

void sfmps_ResetPrm(SfdMpsPrm *prm);

void sfmps_ErrFn(void *hn, int code);

int sfmps_DestroySub(MpsHn *mps);

/* Outbreak's reports with the handle and returns the report */
// src: DW4 src/cri/sfmps.c SFMPS_Create
int SFMPS_Create(SfdPly *hn)  {
    SfdMpsPrm *prm = &hn->mps;
    MpsHn *mps;
    int r;

    hn->trn[1].hn.mps = prm;
    sfmps_ResetPrm(prm);
    mps = MPS_Create();
    if (mps == 0) {
        return sfd_ReportError(hn, 0xFF000D08);
    }
    r = MPS_SetErrFn(mps, (MpsErrFn)sfmps_ErrFn, hn);
    if (r != 0) {
        sfmps_DestroySub(mps);
        return sfd_ReportError(hn, 0xFF000D09);
    }
    prm->mps = mps;
    return r;
}

void sfmps_ResetPrm(SfdMpsPrm *prm);

void sfmps_ErrFn(void *hn, int code);

int sfmps_DestroySub(MpsHn *mps);

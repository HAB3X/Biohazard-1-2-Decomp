// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/mps_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/sfd.h"

void sfmps_SetCustomPketLen(SfdPly *hn);

int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec);

SfdRecSys *sfmps_GetHd(SfdPly *hn);

/* Restores the header and the first picture's texts and times from the work record. */
// src: DW4 src/cri/sfmps.c SFMPS_Seek
int SFMPS_Seek(SfdPly *hn)  {
    SfdRecSys *rec = sfmps_GetHd(hn);
    SfdMpsPrm *prm;
    SfdTim *tim;
    int ret;

    if (rec == 0) {
        return 0;
    }
    if (rec->valid == 0) {
        return 0;
    }
    prm = hn->trn[1].hn.mps;
    SFHDS_ReprocessHdr(hn);
    sfmps_SetCustomPketLen(hn);
    tim = &hn->tim;
    ret = sfmps_ReprocessHdr(hn, prm, rec);
    if (ret == 0) {
        prm->firstVid = rec->stmidVid; /* Outbreak's order */
        prm->firstAud = rec->stmidAud;
        tim->baseTime = rec->scrBase;
        prm->startPts = rec->ptsMin;
    }
    return ret;
}

void sfmps_SetCustomPketLen(SfdPly *hn);

int sfmps_ReprocessHdr(SfdPly *hn, SfdMpsPrm *prm, SfdRecSys *rec);

SfdRecSys *sfmps_GetHd(SfdPly *hn);

// src: DW4 src/cri/sfmps.c SFMPS_GetConcatCnt
int SFMPS_GetConcatCnt(void *sfd)  {
    SfdPly *hn = sfd;
    return hn->trn[1].hn.mps->nPics;
}

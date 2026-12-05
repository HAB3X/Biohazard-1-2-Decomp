// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/mcp.h"
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"

// src: DW4 src/cri/sfdply.c SFD_GetFrm
int SFD_GetFrm(void *sfd, int *out)  {
    SfdPly *h = sfd;
    int result;
    int value;
    *out = 0;
    if (SFLIB_CheckHn(h) != 0) {
        return sfd_ReportError(0, 0xFF000136);
    }
    result = SFTRN_CallTrtTrif(h, 6, 11, (int)out, 0);
    value = *out;
    if (value != 0) {
        h->plyInf.frmOut = 1;
    }
    return result; /* Outbreak's has no frame hook */
}

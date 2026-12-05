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

void sfply_AdjustEtrg(SfdPly *h);

// src: DW4 src/cri/sfdply.c sfply_AdjustEtrg
void sfply_AdjustEtrg(SfdPly *h)  {
    int *c = h->cond;
    unsigned int mask;
    int value;
    mask = 0;
    if (c[SFD_COND_AUDIO] == 1)
        mask = 1;
    if (c[SFD_COND_VIDEO] == 1)
        mask |= 2;
    switch (mask) {
    case 1:
        value = 1;
        break;
    case 2:
        value = 2;
        break;
    case 3:
        value = SFSET_GetCond(h, 25); /* Outbreak's keeps it as it is */
        break;
    default:
        value = 3;
        break;
    }
    SFSET_SetCond(h, 25, value);
}

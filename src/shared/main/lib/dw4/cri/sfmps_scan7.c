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

void sfmps_AdjustAvPlay(SfdPly *hn);

/* Once a stream's output is drained and the transport says so, its play condition is cleared. */
/* Outbreak's: a stream the system header doesn't announce is switched off once its module is prepared */
// src: DW4 src/cri/sfmps.c sfmps_AdjustAvPlay
void sfmps_AdjustAvPlay(SfdPly *hn)  {
    SfdMpsPrm *prm = hn->trn[1].hn.mps;

    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 1 && prm->audioBound == 0 && SFTRN_GetPrepFlg(hn, 6) != 0) {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
    }
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 1 && prm->videoBound == 0 && SFTRN_GetPrepFlg(hn, 7) != 0) {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
    }
}

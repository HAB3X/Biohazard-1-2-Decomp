// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sftim.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/support/softfloat.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim);

// src: DW4 src/cri/sftim.c sftim_ResetVtimeTmr
void sftim_ResetVtimeTmr(SfdPly *hn, SfdTim *tim)  {
    if (SFSET_GetCond(hn, 71) == 1) {
        tim->chg_base = *(volatile int *)&tim->stream_pos;
    } else {
        tim->chg_base = *(volatile int *)&tim->decoded_pos;
    }
}

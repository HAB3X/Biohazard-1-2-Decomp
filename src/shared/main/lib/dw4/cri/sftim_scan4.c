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

void sftim_HnVbIn(SfdPly *hn);

// src: DW4 src/cri/sftim.c SFTIM_VbIn
void SFTIM_VbIn(void)  {
    SfdTimLib *lib = &sfd_lib.tim;
    int i;
    lib->vcount++;
    for (i = 0; i < 8; i++) {
        SfdPly *hn = sfd_lib.hn[i];
        if (hn != 0) { /* Outbreak's counts every handle's vblank */
            sftim_HnVbIn(hn);
        }
    }
}

void sftim_HnVbIn(SfdPly *hn);

// src: DW4 src/cri/sftim.c SFD_SetUsrTimeFn
int SFD_SetUsrTimeFn(void *sfd, SfdTimeFn fn)  {
    SfdPly *hn = sfd;
    if (SFLIB_CheckHn(hn) != 0) {
        return sfd_ReportError(0, 0xFF000123);
    }
    SFTIM_SetTimeFn(hn, fn, 4);
    SFSET_SetCond(hn, 0xF, 4); /* Outbreak's sets the condition for a null function too */
    return 0;
}

void SFTIM_SetTimeFn(void *sfd, SfdTimeFn fn, int index);

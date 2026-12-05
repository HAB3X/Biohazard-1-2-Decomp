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

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

// src: DW4 src/cri/sftim.c SFTIM_GetTime
int SFTIM_GetTime(void *sfd, int *time, int *unit)  {
    SfdPly *hn = sfd;
    SfdTim *tim = &hn->tim;
    if (tim->cached_pos == -5) { /* Outbreak's asks for the time when none is kept */
        return SFTIM_GetNowTime(hn, time, unit);
    }
    *time = tim->cached_pos;
    *unit = tim->cached_rate;
    return 0;
}

int SFTIM_GetNowTime(SfdPly *hn, int *time, int *unit);

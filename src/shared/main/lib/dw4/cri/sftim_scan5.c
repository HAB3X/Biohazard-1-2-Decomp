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

void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate);

void sftim_AddExtClock(SfdPly *hn, int pos, int rate);

// src: DW4 src/cri/sftim.c sftim_AddHnVbIn
void sftim_AddHnVbIn(SfdPly *hn, int pos, int rate)  {
    SfdTim *tim = &hn->tim;
    int delta;
    delta = UTY_MulDiv(sfd_lib.tim.vrate, pos, rate);
    *(volatile int *)&tim->stream_pos += delta; /* Outbreak's takes no lock */
    *(volatile int *)&tim->count += delta;
}

// src: DW4 src/cri/sftim.c sftim_AddExtClock
void sftim_AddExtClock(SfdPly *hn, int pos, int rate)  {
    SfdTim *tim = &hn->tim;
    int delta;
    delta = UTY_MulDiv(tim->rate, pos, rate);
    tim->decoded_pos += delta; /* Outbreak's takes no lock */
}

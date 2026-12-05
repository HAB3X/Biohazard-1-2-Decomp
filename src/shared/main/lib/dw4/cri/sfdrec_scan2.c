// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

int sfsee_GetInSjReadTot(char *ctx);

// src: DW4 src/cri/sfdrec.c sfsee_GetInSjReadTot
int sfsee_GetInSjReadTot(char *ctx)  {
    char *table = (char *)((SfdPly *)ctx)->trn;
    int value;
    /* matching construct: manual — advancing the two base pointers in place reproduces retail's register reuse */
    ctx += ((SfdTrnSlot *)table)->bufOut[0] * 0x74;
    table += ((SfdPly *)ctx)->buf[0].outTr * 0x44;
    value = ((SfdTrnSlot *)table)->readTot;
    if (value < 0) {
        value = -1;
    }
    return value;
}

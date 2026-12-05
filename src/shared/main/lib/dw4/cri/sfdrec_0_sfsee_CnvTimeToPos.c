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

void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out);

void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out);

// src: DW4 src/cri/sfdrec.c sfsee_CnvTimeToPos
void sfsee_CnvTimeToPos(SfdRec *record, int scale, int divisor, int *out)  {
    int delegate = record->delegate;
    if (delegate != 0) {
        sfsee_SearchTimeToPos(delegate, scale, divisor, out);
        return;
    }
    *out = UTY_MulDiv(record->derived, scale, divisor);
}

void sfsee_SearchTimeToPos(int delegate, int scale, int divisor, int *out);

// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdrec.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mps.h"
#include "dw4/cri/uty.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sfdply.h"

void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale);

void sfsee_SearchPosToTime(int delegate, int value, int *out, int *out_scale);

// src: DW4 src/cri/sfdrec.c sfsee_CnvPosToTime
void sfsee_CnvPosToTime(SfdRec *record, int value, int *out, int *out_scale)  {
    int delegate = record->delegate;
    int divisor;
    if (delegate != 0) {
        /* matching construct: manual — forwarding all arguments keeps a2/a3 live, so value is copied to t0 as in retail */
        sfsee_SearchPosToTime(delegate, value, out, out_scale);
        return;
    }
    divisor = record->derived;
    if (divisor <= 0) {
        *out = 0;
    } else {
        *out = UTY_MulDiv(value, 1000, divisor);
    }
    *out_scale = 1000;
}

void sfsee_SearchPosToTime(int delegate, int value, int *out, int *out_scale);

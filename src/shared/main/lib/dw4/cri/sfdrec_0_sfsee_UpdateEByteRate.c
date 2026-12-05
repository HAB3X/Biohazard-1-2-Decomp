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

int sfsee_UpdateEByteRate(SfdPly *hn);

// src: DW4 src/cri/sfdrec.c sfsee_UpdateEByteRate
int sfsee_UpdateEByteRate(SfdPly *hn)  {
    SfdRec *record = hn->see.rec;
    int value = record->byterate;
    int numerator, scale, divisor;
    if (value <= 0) {
        numerator = record->fsize;
        divisor = record->tottime;
        scale = record->tunit;
        if (numerator <= 0 || divisor <= 0) {
            value = record->time;
            if (value > 0) {
                goto store;
            }
            if (numerator <= 0) {
                numerator = record->default_value;
            }
            if (divisor <= 0) {
                divisor = record->default_divisor;
                scale = record->default_scale;
            }
            if (numerator <= 0 || divisor <= 0) {
                goto store;
            }
        }
        value = UTY_MulDiv(numerator, scale, divisor);
    }
store:
    record->derived = value;
    return value;
}

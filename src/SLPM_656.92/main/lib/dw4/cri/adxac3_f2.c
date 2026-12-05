// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxac3.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define ADXB_Ac3TermSupply func_00122B00
#define adxb_ac3_termsupplyfn D_001F1D18
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/cri/sj.h"

extern void (*adxb_ac3_termsupplyfn)(void *ac3);

// src: DW4 src/cri/adxac3.c ADXB_Ac3TermSupply
void ADXB_Ac3TermSupply(AdxbObj *adxb)  {
    if (adxb->ac3 != 0) {
        adxb_ac3_termsupplyfn(adxb->ac3);
    }
}

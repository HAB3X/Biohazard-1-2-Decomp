// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define ADXB_Finish func_00124498
#define ADXPD_Finish func_00134A78
#define SKG_Finish func_001241F8
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/skg.h"

extern AdxbObj adxb_obj[16];

// src: DW4 src/cri/adxb.c ADXB_Finish
void ADXB_Finish(void)  {
    ADXPD_Finish();
    SKG_Finish();
    memset(adxb_obj, 0, sizeof(adxb_obj));
}

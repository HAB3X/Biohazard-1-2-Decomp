// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxsjd.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define adxsjd_objs adxsjd_obj
#include "dw4/cri/adxsjd_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb_ob.h" /* Outbreak's layout */
#include "dw4/cri/adxb.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/string.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/adxdcd.h"

extern AdxSjdObj adxsjd_objs[ADXSJD_MAX_OBJ];

// src: DW4 src/cri/adxsjd.c ADXSJD_Init
void ADXSJD_Init(void)  {
    ADXB_Init();
    memset(adxsjd_objs, 0, sizeof(adxsjd_objs));
}

// src: DW4 src/cri/adxsjd.c ADXSJD_GetNumChan
int ADXSJD_GetNumChan(AdxSjdObj *sjd)  {
    return ADXB_GetNumChan(sjd->adxb);
}

// src: DW4 src/cri/adxsjd.c ADXSJD_GetOutBps
int ADXSJD_GetOutBps(AdxSjdObj *sjd)  {
    return ADXB_GetOutBps(sjd->adxb);
}

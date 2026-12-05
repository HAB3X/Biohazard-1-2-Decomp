// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxt.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxt_detach_ahx m2vapi_SetUsrSj
#include "dw4/cri/cri_adxt.h"
#include "dw4/string.h"
#include "dw4/sony/libkernl.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/adxrna.h"
#include "dw4/cri/adxsjd.h"
#include "dw4/cri/adxstm.h"
#include "dw4/cri/adxamp.h"
#include "dw4/cri/adxdcd.h"
#include "dw4/cri/adxcrs.h"
#include "dw4/cri/adxerrs.h"
#include "dw4/cri/cri_adxf.h"
#include "dw4/cri/sj.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/ps2rna.h"

extern AdxtHookFunc adxt_detach_ahx;

// src: DW4 src/cri/adxt.c ADXT_DetachAhx
void ADXT_DetachAhx(AdxtObj *adxt) __asm__("M2V_SetUsrSj");

void ADXT_DetachAhx(AdxtObj *adxt)  {
    if (adxt_detach_ahx != 0) {
        adxt_detach_ahx(adxt);
    }
}

int ADXRNA_GetOutMode__as_ADXM_Unlock(void) __asm__("ADXM_Unlock");

// src: DW4 src/cri/adxt.c ADXT_GetOutMode
int ADXT_GetOutMode(void) __asm__("SFLIB_UnlockCs");

int ADXT_GetOutMode(void)  {
    return ADXRNA_GetOutMode__as_ADXM_Unlock();
}

// src: DW4 src/cri/adxt.c ADXT_GetDrctLvl
int ADXT_GetDrctLvl(AdxtObj *adxt) __asm__("SFMEM_Init");

int ADXT_GetDrctLvl(AdxtObj *adxt)  {
    return 0;
}

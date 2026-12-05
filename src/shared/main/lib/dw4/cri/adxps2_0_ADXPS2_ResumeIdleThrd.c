// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_mwidle_thid adxm_id_mwidle
#define adxm_usridle_thid adxm_id_usridle
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern volatile int adxm_mwidle_thid;

extern volatile int adxm_usridle_thid;

void adxm_WakeupThread(int threadId);

int adxm_ResumeThread(int threadId);

int adxm_IsSetupThrdEx(void);

void adxm_WakeupThread(int threadId);

int adxm_ResumeThread(int threadId);

int adxm_IsSetupThrdEx(void);

// src: DW4 src/cri/adxps2.c ADXPS2_ResumeIdleThrd
void ADXPS2_ResumeIdleThrd(void)  {
    if (adxm_ResumeThread(adxm_mwidle_thid) == adxm_mwidle_thid) {
        adxm_WakeupThread(adxm_mwidle_thid);
    }
    if (adxm_IsSetupThrdEx() == 1 && adxm_ResumeThread(adxm_usridle_thid) == adxm_usridle_thid) {
        adxm_WakeupThread(adxm_usridle_thid);
    }
}

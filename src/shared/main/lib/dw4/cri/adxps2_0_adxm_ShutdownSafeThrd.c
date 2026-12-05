// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_ResumeThread ResumeThread
#define adxm_safe_exit_request adxm_safe_loop
#define adxm_safe_exited adxm_safe_exit
#define adxm_safe_thid adxm_id_safe
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern volatile int adxm_safe_thid;

extern volatile long long adxm_safe_exit_request;

extern volatile long long adxm_safe_exited;

int adxm_ResumeThread(int threadId);

void adxm_ShutdownSafeThrd(void);

int adxm_ResumeThread(int threadId);

// src: DW4 src/cri/adxps2.c adxm_ShutdownSafeThrd
void adxm_ShutdownSafeThrd(void)  {
    while (adxm_safe_exited == 0) {
        adxm_safe_exit_request = 1;
        ChangeThreadPriority(adxm_safe_thid, 1);
        WakeupThread(adxm_safe_thid);
        adxm_ResumeThread(adxm_safe_thid);
    }
    adxm_safe_exited = 0;
    adxm_safe_exit_request = 0;
    adxm_safe_thid = 0;
}

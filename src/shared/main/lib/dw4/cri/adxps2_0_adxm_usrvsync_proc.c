// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern volatile int adxm_usrvsync_busy;

extern long long adxm_usrvsync_count;

extern volatile long long adxm_usrvsync_exit_request;

extern volatile long long adxm_usrvsync_exited;

void adxm_SleepThread(void);

#define ADXM_SET_BUSY(flag) do { (flag) = 1; } while (0)

// src: DW4 src/cri/adxps2.c adxm_usrvsync_proc
void adxm_usrvsync_proc(void *arg)  {
    while (adxm_usrvsync_exit_request == 0) {
        adxm_usrvsync_count++;
        ADXM_SET_BUSY(adxm_usrvsync_busy);
        SVM_ExecSvrUsrVsync();
        adxm_usrvsync_busy = 0;
        adxm_SleepThread();
    }
    adxm_usrvsync_exited = 1;
    ExitDeleteThread();
}

void adxm_SleepThread(void);

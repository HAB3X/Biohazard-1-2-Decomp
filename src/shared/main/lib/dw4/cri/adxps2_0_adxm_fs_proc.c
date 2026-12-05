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

extern volatile int adxm_fs_busy;

extern volatile long long adxm_fs_count;

extern volatile long long adxm_fs_exit_request;

extern volatile long long adxm_fs_exited;

extern unsigned short adxm_fs_bgcolor;

void adxm_SleepThread(void);

// src: DW4 src/cri/adxps2.c adxm_fs_proc
void adxm_fs_proc(void *arg)  {
    while (adxm_fs_exit_request == 0) {
        adxm_fs_count++;
        adxm_fs_busy = 1;
        if (adxm_fs_bgcolor != 0) {
            *(volatile unsigned long long *)0x120000E0 = adxm_fs_bgcolor;
        }
        SVM_ExecSvrFs();
        if (adxm_fs_bgcolor != 0) {
            *(volatile unsigned long long *)0x120000E0 = 0;
        }
        adxm_fs_busy = 0;
        adxm_SleepThread();
    }
    adxm_fs_exited = 1;
    ExitDeleteThread();
}

void adxm_SleepThread(void);

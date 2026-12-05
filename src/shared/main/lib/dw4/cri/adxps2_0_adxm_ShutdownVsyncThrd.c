// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_ResumeThread ResumeThread
#define adxm_vsync_exit_request adxm_vsync_loop
#define adxm_vsync_exited adxm_vsync_exit
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern volatile int adxm_vsync_thid;

extern volatile long long adxm_vsync_exit_request;

extern volatile long long adxm_vsync_exited;

int adxm_ResumeThread(int threadId);

void adxm_ShutdownVsyncThrd(void);

int adxm_ResumeThread(int threadId);

// src: DW4 src/cri/adxps2.c adxm_ShutdownVsyncThrd
void adxm_ShutdownVsyncThrd(void)  {
    while (adxm_vsync_exited == 0) {
        adxm_vsync_exit_request = 1;
        ChangeThreadPriority(adxm_vsync_thid, 1);
        WakeupThread(adxm_vsync_thid);
        adxm_ResumeThread(adxm_vsync_thid);
    }
    adxm_vsync_exited = 0;
    adxm_vsync_exit_request = 0;
    adxm_vsync_thid = 0;
}

// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_main_init_prio adxm_main_prio_def
#define adxm_main_thid adxm_id_main
#define adxm_setup_count adxm_init_level
#define adxm_usridle_mode adxm_init_ex
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern int adxm_usridle_mode;

extern int adxm_setup_count;

extern volatile int adxm_main_thid;

extern int adxm_main_init_prio;

void adxm_ShutdownMwIdleThrd(void);

void adxm_ShutdownVsyncThrd(void);

void adxm_ShutdownFsThrd(void);

void adxm_ShutdownSafeThrd(void);

void adxm_ShutdownPreProcedure(void);

void adxm_delete_usridle_thrd(void);

void adxm_ShutdownMwIdleThrd(void);

void adxm_ShutdownVsyncThrd(void);

void adxm_ShutdownFsThrd(void);

void adxm_delete_usrvsync_thrd(void);

void adxm_ShutdownSafeThrd(void);

// src: DW4 src/cri/adxps2.c ADXM_ShutdownThrdEx
void ADXM_ShutdownThrdEx(void)  {
    if (--adxm_setup_count == 0) {
        adxm_ShutdownPreProcedure();
        adxm_delete_usridle_thrd();
        adxm_ShutdownMwIdleThrd();
        adxm_ShutdownFsThrd();
        adxm_ShutdownVsyncThrd();
        adxm_delete_usrvsync_thrd();
        adxm_ShutdownSafeThrd();
        ChangeThreadPriority(adxm_main_thid, adxm_main_init_prio);
        SVM_SetCbLock(0, 0);
        SVM_SetCbUnlock(0, 0);
        adxm_usridle_mode = 0;
        SVM_Finish();
    }
}

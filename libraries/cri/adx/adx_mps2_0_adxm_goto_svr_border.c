// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2 -fno-optimize-sibling-calls
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_goto_svr_border.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   Words used here: a loop is a stretch of a sound that plays again and again, as music does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#if defined(TARGET_PS2)

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_goto_border_flag;

#else

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_goto_border_flag;

#endif
#if defined(TARGET_PS2)
#else
#endif

Sint32 adxm_ResumeThread(Sint32 tid);

Sint32 adxm_SuspendThread(Sint32 tid);

void adxm_WakeupThread(Sint32 tid);

extern char D_0021C138[];

/* Lets one of the library's background jobs run until it reaches its next handover point (the place in its loop where
   it clears adxm_goto_border_flag, the "get to the border" mark), then puts it back to sleep. In: `tid`, the job;
   `priority`, the priority to leave it with. It wakes the job at most 200,000,000 times; if the job has still not
   got there, an internal error is reported.
   Code note: this file's first line turns one compiler setting off (lead ruling 2026-12-23); only then does the code
   rebuild the game's exact bytes. The game works the same.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_goto_svr_border
void adxm_goto_svr_border(Sint32 tid, Sint32 priority)  {
    Sint32 var_s0;

    if (tid != TH_SELF) {
        adxm_goto_border_flag = 1;

        ChangeThreadPriority(tid, adxm_save_tprm[0]);

        for (var_s0 = 0; var_s0 < 200000000; var_s0++) {
            adxm_WakeupThread(tid);
            adxm_ResumeThread(tid);

            if (adxm_goto_border_flag == 0) {
                break;
            }
        }

        if (var_s0 == 200000000) {
            SVM_CallErr1(D_0021C138 /* "1060102: Internal Error: adxm_goto_svr_border" */);
        }

        ChangeThreadPriority(tid, priority);
        adxm_SuspendThread(tid);
    }
}

#if defined(TARGET_PS2)
#else
#endif

void adxm_WakeupThread(Sint32 tid);

Sint32 adxm_ResumeThread(Sint32 tid);

Sint32 adxm_SuspendThread(Sint32 tid);

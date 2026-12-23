// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_goto_svr_border.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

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

#ifdef NON_MATCHING /* adxm_goto_svr_border: 23 words off (62 for 54): without the empty while (0) after the last call
   the compiler makes a tail call and lays the code out differently; nothing shows the original had one (the trick came
   with the SF3 3rd Strike donor). Tried a plain call, a cast call with return, a return at the end.
   2026-12-23 (ng-A): the whole difference (loop layout too) is gcc's sibling-call pass: -fno-optimize-sibling-calls
   gives the game's 54 words exactly, and so does a dead store after the last call (`var_s0 = 0;`); the file's other
   functions tail-call (adxm_goto_mwidle_border), so it is not the file's flag. Some statement followed the call;
   kept a draft until the lead rules on the dead-store form. -g, -g3, -freorder-blocks: no change */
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
#endif

#if defined(TARGET_PS2)
#else
#endif

void adxm_WakeupThread(Sint32 tid);

Sint32 adxm_ResumeThread(Sint32 tid);

Sint32 adxm_SuspendThread(Sint32 tid);

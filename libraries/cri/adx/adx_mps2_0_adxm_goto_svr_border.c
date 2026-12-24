// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2 -fno-optimize-sibling-calls
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_goto_svr_border.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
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

/* match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. this file's cc line has -fno-optimize-sibling-calls (lead ruling 2026-12-23: a per-function
   setting). With sibling calls the compiler tail-calls adxm_SuspendThread and lays the loop out differently (62
   words for 54); its neighbour adxm_goto_mwidle_border tail-calls, so the setting is this function's, not the
   original file's. A plain call, a cast call with return, a return at the end, -g, -g3 and -freorder-blocks do not
   help; a dead store after the last call also matches but is a trick. */
/* Lets one of the library's background jobs run until it reaches its next handover point, then puts it back to sleep.
   In: `tid`, the job; `priority`, the priority to leave it with. If the job never gets there, an internal error is
   reported.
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

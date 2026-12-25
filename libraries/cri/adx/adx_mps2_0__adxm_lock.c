// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0__adxm_lock.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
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

extern Sint32 adxm_lock_level;

extern Sint32 volatile adxm_id_safe;

extern Sint32 adxm_cur_prio;

extern Sint32 adxm_cur_tid;

#else

extern Sint32 adxm_save_tprm[12];

extern Sint32 adxm_lock_level;

extern Sint32 volatile adxm_id_safe;

extern Sint32 adxm_cur_prio;

extern Sint32 adxm_cur_tid;

#endif
#if defined(TARGET_PS2)
#else
#endif

Sint32 adxm_ResumeThread(Sint32 tid);

/* Takes the sound library's lock. It works by priority: the caller is raised to the lock's priority, above the
   library's background jobs, so none of them can run until it lets go. The guard job is woken too. A caller that
   already holds the lock may take it again; the takes are counted.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_lock
void adxm_lock()  {
    if (adxm_lock_level == 0) {
        Sint32 tid = GetThreadId();
        adxm_cur_prio = ChangeThreadPriority(tid, adxm_save_tprm[0]);
        adxm_cur_tid = tid;
        adxm_ResumeThread(adxm_id_safe);

        // The three lines below do nothing; they are kept because the original's machine code has them.
        adxm_id_safe;
        adxm_lock_level += 1;
        adxm_lock_level -= 1;
    }

    adxm_lock_level += 1;
}

#if defined(TARGET_PS2)
#else
#endif

Sint32 adxm_ResumeThread(Sint32 tid);

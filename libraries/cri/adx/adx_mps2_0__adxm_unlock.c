// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0__adxm_unlock.c */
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

extern Sint32 adxm_lock_level;

extern Sint32 volatile adxm_id_safe;

extern Sint32 adxm_cur_prio;

#else

extern Sint32 adxm_lock_level;

extern Sint32 volatile adxm_id_safe;

extern Sint32 adxm_cur_prio;

#endif
#if defined(TARGET_PS2)
#else
#endif

Sint32 adxm_SuspendThread(Sint32 tid);

/* Gives the sound library's lock back. When the last of the counted takes lets go, the guard job is put back
   to sleep and the caller returns to its own priority. The count is never left below 0.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_unlock
void adxm_unlock()  {
    if (--adxm_lock_level == 0) {
        adxm_SuspendThread(adxm_id_safe);
        adxm_id_safe;   /* does nothing; kept because the original's machine code reads the value here */
        ChangeThreadPriority(GetThreadId(), adxm_cur_prio);
    }

    if (adxm_lock_level < 0) {
        adxm_lock_level = 0;
    }
}

#if defined(TARGET_PS2)
#else
#endif

Sint32 adxm_SuspendThread(Sint32 tid);

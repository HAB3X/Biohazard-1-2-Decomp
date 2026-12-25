// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_ShutdownMwIdleThrd.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define adxm_id_mwidle adxm_id_usridle
#define adxm_mwidle_exit adxm_usridle_exit
#define adxm_mwidle_loop adxm_usridle_loop
#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#if defined(TARGET_PS2)

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

extern Sint64 volatile adxm_mwidle_loop;

extern Sint64 volatile adxm_mwidle_exit;

extern Sint64 volatile adxm_usridle_loop;

extern Sint64 volatile adxm_usridle_exit;

#else

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

extern Sint64 volatile adxm_mwidle_loop;

extern Sint64 volatile adxm_mwidle_exit;

extern Sint64 volatile adxm_usridle_loop;

extern Sint64 volatile adxm_usridle_exit;

#endif
#if defined(TARGET_PS2)
#else
#endif


void adxm_delete_usridle_thrd();

#if defined(TARGET_PS2)
#else
#endif

/* Stops the game's own idle job inside the sound library (the "user idle" job): sets its "stop" mark, raises it to
   priority 1 (the highest: a lower number runs first) and keeps waking it until it reports it has ended. It runs when
   the sound library shuts its background jobs down (ADXM_ShutdownThrdEx). The code is the donor's
   adxm_ShutdownMwIdleThrd; the #define lines at the top of this file swap its names for the user idle job's.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_ShutdownMwIdleThrd (the same bytes as this function, under the donor's name)
void adxm_delete_usridle_thrd()  {
    while (adxm_mwidle_exit == 0) {
        adxm_mwidle_loop = 1;
        ChangeThreadPriority(adxm_id_mwidle, 1);
        WakeupThread(adxm_id_mwidle);
        ResumeThread(adxm_id_mwidle);
    }

    adxm_mwidle_exit = 0;
    adxm_mwidle_loop = 0;
    adxm_id_mwidle = 0;
}

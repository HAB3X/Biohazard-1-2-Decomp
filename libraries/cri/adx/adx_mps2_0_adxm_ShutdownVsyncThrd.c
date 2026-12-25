// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* BOTH GAMES | libraries > cri > adx > adx_mps2_0_adxm_ShutdownVsyncThrd.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define adxm_id_vsync adxm_id_mwidle
#define adxm_vsync_exit adxm_mwidle_exit
#define adxm_vsync_loop adxm_mwidle_loop
#include "cri/common_11.h"
#include "cri/svm_2.h"
#include "cri/cri_adxt_2.h"
#include "cri/adx_ps2_2.h"
#include "cri/cri_xpt_2.h"
#include "cri/eekernel_7.h"
#include "cri/eeregs_4.h"
#if defined(TARGET_PS2)

extern Sint32 volatile adxm_id_vsync;

extern Sint32 volatile adxm_id_mwidle;

extern Sint64 volatile adxm_vsync_loop;

extern Sint64 volatile adxm_vsync_exit;

extern Sint64 volatile adxm_mwidle_loop;

extern Sint64 volatile adxm_mwidle_exit;

#else

extern Sint32 volatile adxm_id_vsync;

extern Sint32 volatile adxm_id_mwidle;

extern Sint64 volatile adxm_vsync_loop;

extern Sint64 volatile adxm_vsync_exit;

extern Sint64 volatile adxm_mwidle_loop;

extern Sint64 volatile adxm_mwidle_exit;

#endif
#if defined(TARGET_PS2)
#else
#endif

void adxm_ShutdownMwIdleThrd();


void adxm_ShutdownMwIdleThrd();

#if defined(TARGET_PS2)
#else
#endif

void adxm_ShutdownMwIdleThrd();

/* Stops the sound library's own idle job (the low-priority job that does the library's background work, "MwIdle" in
   CRI's names): sets its "stop" mark, raises it to priority 1 (the highest: a lower number runs first) and keeps
   waking it until it reports it has ended. It runs when the sound library shuts its background jobs down
   (ADXM_ShutdownThrd, ADXM_ShutdownThrdEx).
   The code below is the donor's adxm_ShutdownVsyncThrd (the screen-refresh job's twin), so it uses that job's names;
   the #define lines at the top of this file swap them for the idle job's names, so it stops the idle job, as its own
   name says.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_ShutdownVsyncThrd (the same bytes as this function, under the donor's name)
void adxm_ShutdownMwIdleThrd()  {
    while (adxm_vsync_exit == 0) {
        adxm_vsync_loop = 1;
        ChangeThreadPriority(adxm_id_vsync, 1);
        WakeupThread(adxm_id_vsync);
        ResumeThread(adxm_id_vsync);
    }

    adxm_vsync_exit = 0;
    adxm_vsync_loop = 0;
    adxm_id_vsync = 0;
}

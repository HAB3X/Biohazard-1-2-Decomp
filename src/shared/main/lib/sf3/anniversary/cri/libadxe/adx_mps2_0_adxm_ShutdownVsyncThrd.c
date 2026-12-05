// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_id_vsync adxm_id_mwidle
#define adxm_vsync_exit adxm_mwidle_exit
#define adxm_vsync_loop adxm_mwidle_loop
#include "sf3/common.h"
#include "sf3/private/libadxe/svm.h"
#include "sf3/cri_adxt.h"
#include "sf3/adx_ps2.h"
#include "sf3/cri_xpt.h"
#include "sf3/eekernel.h"
#include "sf3/eeregs.h"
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

void adxm_ShutdownVsyncThrd() __asm__("adxm_ShutdownMwIdleThrd");

void adxm_ShutdownVsyncThrd();

#if defined(TARGET_PS2)
#else
#endif

void adxm_ShutdownMwIdleThrd();

// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_ShutdownVsyncThrd
void adxm_ShutdownVsyncThrd()  {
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

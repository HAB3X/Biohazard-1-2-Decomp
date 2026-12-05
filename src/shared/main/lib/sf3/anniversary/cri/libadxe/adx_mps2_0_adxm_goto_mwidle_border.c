// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/adx_mps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_id_mwidle adxm_id_usridle
#define adxm_save_tprm D_001F29E4
#include "sf3/common.h"
#include "sf3/private/libadxe/svm.h"
#include "sf3/cri_adxt.h"
#include "sf3/adx_ps2.h"
#include "sf3/cri_xpt.h"
#include "sf3/eekernel.h"
#include "sf3/eeregs.h"
#if defined(TARGET_PS2)

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

#else

extern Sint32 adxm_save_tprm[12];

extern Sint32 volatile adxm_id_mwidle;

extern Sint32 volatile adxm_id_usridle;

#endif
#if defined(TARGET_PS2)
#else
#endif

void adxm_goto_svr_border(Sint32 tid, Sint32 priority);

// src: SF3 src/anniversary/cri/libadxe/adx_mps2.c adxm_goto_mwidle_border
void adxm_goto_mwidle_border() __asm__("adxm_goto_usridle_border");

void adxm_goto_mwidle_border()  {
    adxm_goto_svr_border(adxm_id_mwidle, adxm_save_tprm[6]);
}

#if defined(TARGET_PS2)
#else
#endif

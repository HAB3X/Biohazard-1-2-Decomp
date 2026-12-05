// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxps2.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define adxm_mwidle_exit_request adxm_mwidle_loop
#define adxm_safe_exit_request adxm_safe_loop
#define adxm_usridle_exit_request adxm_usridle_loop
#define adxm_vsync_exit_request adxm_vsync_loop
#include "dw4/support/eekernel.h"
#include "dw4/cri/svm.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/cri_adxt.h"
#include "dw4/cri/adxmsg.h"

extern volatile long long adxm_safe_exit_request;

extern volatile long long adxm_usrvsync_exit_request;

extern volatile long long adxm_vsync_exit_request;

extern volatile long long adxm_fs_exit_request;

extern volatile long long adxm_mwidle_exit_request;

extern volatile long long adxm_usridle_exit_request;

// src: DW4 src/cri/adxps2.c adxm_ShutdownPreProcedure
void adxm_ShutdownPreProcedure(void)  {
    adxm_safe_exit_request = 1;
    adxm_usrvsync_exit_request = 1;
    adxm_vsync_exit_request = 1;
    adxm_fs_exit_request = 1;
    adxm_mwidle_exit_request = 1;
    adxm_usridle_exit_request = 1;
}

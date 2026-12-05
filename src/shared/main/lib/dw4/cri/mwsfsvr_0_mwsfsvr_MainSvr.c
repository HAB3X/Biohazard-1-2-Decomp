// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sj.h"
#include "dw4/string.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/adx_ps2.h"
#include "dw4/cri/lsc.h"
#include "dw4/cri/svm.h"
#include "dw4/newlib/newlib_stdio.h"

int mwsfsvr_IsDecSvr(void);

int mwsfsvr_ExecVsync(void *obj);

int mwsfsvr_ExecServer(void *obj);

// src: DW4 src/cri/mwsfsvr.c mwsfsvr_MainSvr
int mwsfsvr_MainSvr(void *obj)  {
    int result = 0;
    int thrd = ADXM_IsSetupThrd();

    if (thrd == 1) {
        if (mwsfsvr_IsDecSvr() == thrd) {
            result = mwsfsvr_ExecServer(obj);
        }
    } else {
        mwsfsvr_ExecVsync(obj);
        result = mwsfsvr_ExecServer(obj);
    }
    return result;
}

int mwsfsvr_IsDecSvr(void);

int mwsfsvr_ExecVsync(void *obj);

int mwsfsvr_ExecServer(void *obj);

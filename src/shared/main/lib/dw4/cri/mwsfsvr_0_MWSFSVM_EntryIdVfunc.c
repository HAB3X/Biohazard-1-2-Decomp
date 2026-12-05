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

extern enum {
    SVM_SVR_VINT = 0,
    SVM_SVR_VSYNC = 2,
    SVM_SVR_MAIN = 5,
    SVM_SVR_MWIDLE = 6
};

extern int mwsfsvr_vsync_svr_id;

void MWSFSVM_EntryVint(void (*fn)(void *obj), void *obj);

// src: DW4 src/cri/mwsfsvr.c MWSFSVM_EntryIdVfunc
void MWSFSVM_EntryIdVfunc(int id, SvmSvrFunc fn, void *obj)  {
    SVM_SetCbSvrId(SVM_SVR_VSYNC, id, fn, obj);
    mwsfsvr_vsync_svr_id = id;
}

void mwPlyEntryErrFn(void (*fn)(void *obj, const char *msg), void *obj);

void mwsfsvr_SetIdleHook(void (*fn)(void *obj), void *obj);

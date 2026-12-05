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

extern char mwsfd_err_msg[256];

void mwl_callErrCb(const char *msg);

// src: DW4 src/cri/mwsfsvr.c MWSFSVM_Error
void MWSFSVM_Error(const char *format, ...)  {
    va_list args;

    memset(mwsfd_err_msg, 0, sizeof(mwsfd_err_msg));
    __builtin_stdarg_start(args, format);
    vsprintf(mwsfd_err_msg, format, args);
    mwl_callErrCb(mwsfd_err_msg);
    __builtin_va_end(args);
}

void mwl_callErrCb(const char *msg);

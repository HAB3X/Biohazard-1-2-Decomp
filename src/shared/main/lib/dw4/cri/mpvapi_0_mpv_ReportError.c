// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mpv_err_global mpverrinf
#include "dw4/cri/mpv_ob.h" /* Outbreak's layout */
#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

extern MpvErrObj mpv_err_global;

int mpv_CallErrFn(MpvErrObj *err, int code);

// src: DW4 src/cri/mpvapi.c mpv_ReportError
int MPVERR_SetCode(MpvHn *mpv, int code)  {
    if (mpv == 0) {
        mpv_CallErrFn(&mpv_err_global, code);
    } else {
        mpv_CallErrFn(&mpv->err, code);
    }
    return code;
}

int mpv_CallErrFn(MpvErrObj *err, int code);

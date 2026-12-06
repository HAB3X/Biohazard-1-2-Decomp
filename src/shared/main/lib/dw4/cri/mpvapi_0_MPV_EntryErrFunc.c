// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mpv_ReportError MPVERR_SetCode
#include "dw4/cri/mpv_ob.h" /* Outbreak's layout */
#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

// src: DW4 src/cri/mpvapi.c MPV_EntryErrFunc
void MPV_SetErrFunc(MpvHn *mpv, int (*fn)(void *arg), void *arg)  {
    MpvErrObj *err;

    if (MPVLIB_CheckHn(mpv) != 0) {
        mpv_ReportError(0, 0xFF030203);
        return;
    }
    err = &mpv->err;
    err->fn = fn;
    err->arg = arg;
}

int mpv_ReportError(MpvHn *mpv, int code);

/* The handle's error object (m2v_GetErrInf's shape). */
/* likely: MPV_GetErrInf (high; m2v_GetErrInf's code on the MPV handle) */
int MPV_copy_handle_error_record_20_bytes_candidate(MpvHn *mpv, MpvErrObj *inf)  {
    int err = MPVLIB_CheckHn(mpv);

    if (err != 0) {
        return mpv_ReportError(0, 0xFF030204);
    }
    *inf = mpv->err;
    return err;
}

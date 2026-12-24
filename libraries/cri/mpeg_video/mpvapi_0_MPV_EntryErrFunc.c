// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_EntryErrFunc.c */
/* CRI MPV movie decoder: a handle's error function and error record.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: the picture decoder (MPV) unpacks a movie's pictures; error numbers starting 0xFF are CRI's (listed
   in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Sets the function a picture decoder calls on an error, and a value handed to it. A record that is not a valid
   decoder is reported as error 0xFF030203.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_EntryErrFunc (the same bytes as this function, under the donor's name)
void MPV_SetErrFunc(MpvHn *mpv, int (*fn)(void *arg), void *arg) {
    MpvErrObj *err;

    if (MPVLIB_CheckHn(mpv) != 0) {
        mpv_ReportError(0, 0xFF030203);
        return;
    }
    err = &mpv->err;
    err->fn = fn;
    err->arg = arg;
}

/* Copies out a picture decoder's error record. Out: 0, or error 0xFF030204.
   likely: MPV_GetErrInf (high; m2v_GetErrInf's code on the MPV handle)
   Games: Both games.
   Versions: Japanese. */
int MPV_copy_error_record(MpvHn *mpv, MpvErrObj *inf) {
    int err = MPVLIB_CheckHn(mpv);

    if (err != 0) {
        return mpv_ReportError(0, 0xFF030204);
    }
    *inf = mpv->err;
    return err;
}

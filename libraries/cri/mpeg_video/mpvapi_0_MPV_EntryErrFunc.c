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

/* Sets the function a picture decoder calls on an error, and a value handed to it. Runs when the game makes its movie
   player, before a movie plays (SFMPV_Create). A record that is not a valid decoder is reported as error 0xFF030203.
   Name: from Monster Hunter's symbol table (CRI's own name); Digimon World 4's decomp calls the same code
   MPV_EntryErrFunc.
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

/* Copies out a picture decoder's error record (its last error number and error function). Nothing in the game calls
   it. Out: 0, or error 0xFF030204 when the record is not a decoder in use.
   Name: worked out from what it does (first given by a fan's label list). CRI's own name is likely MPV_GetErrInf: its
   code is the same as the MPEG-2 decoder's m2v_GetErrInf.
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

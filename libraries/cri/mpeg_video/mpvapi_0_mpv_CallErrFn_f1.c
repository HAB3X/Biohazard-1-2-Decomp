// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > mpeg video > mpvapi_0_mpv_CallErrFn_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/mpv.h"

/* Reports a fault of the movie decoder: stores its error number in the decoder's error record (the place that keeps
   the last fault) and, when the number is not 0, runs the error function the game set there, if any. In this game
   faults only show on the debug console, a developer's screen. In: `err`, the error record; `code`, the error number
   (see "error code" in libraries/README.md). Runs whenever the picture decoder records a fault (MPVERR_SetCode),
   while a movie plays. Out: the error function's answer; 0 when the number is 0 or no function is set. The same box,
   `code`, holds the function while it is tested: that is how the original was written, and writing it any other way
   changes the game's code.
   Name: from Digimon World 4's decomp.
   Games: File 1 only.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c mpv_CallErrFn
int mpv_CallErrFn(MpvErrObj *err, int code)  {
    err->code = code;
    if (code != 0) {
        code = (int)err->fn;
        if (code != 0) {
            code = err->fn(err->arg);
        }
    }
    return code;
}

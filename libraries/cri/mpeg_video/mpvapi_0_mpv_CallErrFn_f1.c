// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > mpeg video > mpvapi_0_mpv_CallErrFn_f1.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/mpv.h"

/* Stores an error number in an error record and, when it is not 0, calls the record's error function, if one is set.
   match: a note for programmers: the code is spelled this way because only this spelling rebuilds the game's exact
   machine code. code also holds the callback while it is tested; a direct test of err->fn gives other registers.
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

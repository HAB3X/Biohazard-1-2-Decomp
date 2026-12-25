// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_mpv_ReportError.c */
/* CRI MPV movie decoder: reporting an error.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: the picture decoder (MPV) unpacks a movie's pictures.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_err_global mpverrinf
#include "cri/mpv_ob.h" /* Outbreak's layout */

int mpv_CallErrFn(MpvErrObj *err, int code);

/* Records an error number for a picture decoder, or for the library when none is given, and calls the error function.
   Runs when a picture-decoder job fails, for example when it is handed a record that is not a decoder in use. Out:
   the number.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c mpv_ReportError (the same bytes as this function, under the donor's name)
int MPVERR_SetCode(MpvHn *mpv, int code) {
    if (mpv == 0) {
        mpv_CallErrFn(&mpv_err_global, code);
    } else {
        mpv_CallErrFn(&mpv->err, code);
    }
    return code;
}

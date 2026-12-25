// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_GetLinkFlg.c */
/* CRI MPV movie decoder: the group-of-pictures flags.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: error numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Gives two marks of the current group of pictures: "stands alone" and "cut off by an edit". Runs while a movie plays,
   when the movie decoder checks for pictures it cannot show (sfmpv_UpdateDefect). Out: 0, or error 0xFF03020E when
   the record is not a decoder in use.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_GetLinkFlg
int MPV_GetLinkFlg(MpvHn *mpv, int *inf3, int *inf4) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020E);
    }
    *inf3 = mpv->closedGop;
    *inf4 = mpv->brokenLink;
    return 0;
}

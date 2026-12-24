// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_GetBitRate.c */
/* CRI MPV movie decoder: the bit rate and the picture's attributes.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); error numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Gives the movie's data rate as the header states it, in units of 400 bits a second. Out: 0, or error 0xFF03020D.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_GetBitRate
int MPV_GetBitRate(MpvHn *mpv, int *bitRate) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020D);
    }
    *bitRate = mpv->bitRate;
    return 0;
}

/* Copies out the details of the current picture (84 bytes). Out: 0, or error 0xFF03020C.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_GetPicInf (the same bytes as this function, under the donor's name)
int MPV_copy_pic_attributes(MpvHn *mpv, M2vPicAtr *picatr) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020C);
    }
    *picatr = mpv->picInf;
    return 0;
}

// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvapi_0_MPV_GetVbvBufSiz.c */
/* CRI MPV movie decoder: the input buffer the stream asks for.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   Words used here: error numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

/* Gives the size of the waiting area the movie asks for, in bytes (the header states it in units of 2,048 bytes); its
   starting delay, as the header states it; and how many bytes arrive during that delay at the movie's data rate (-1
   when the header's rate is 0x3FFFF, the MPEG mark for "the rate is not fixed"). Runs when the movie decoder reads a
   movie's first picture (sfmpv_FirstPicAtr). Out: 0, or error 0xFF03020F when the record is not a decoder in use.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvapi.c MPV_GetVbvBufSiz
int MPV_GetVbvBufSiz(MpvHn *mpv, int *size, int *delay, int *bytes) {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020F);
    }
    *size = mpv->vbvBufferSize << 11;
    *delay = mpv->vbvDelay;
    if (mpv->bitRate == 0x3FFFF) {
        *bytes = -1;
    } else {
        /* The delay is in 90,000ths of a second and the rate in units of 50 bytes a second, so delay times rate,
           divided by 1,800, is the bytes. */
        *bytes = mpv->vbvDelay * mpv->bitRate / 1800;
    }
    return 0;
}

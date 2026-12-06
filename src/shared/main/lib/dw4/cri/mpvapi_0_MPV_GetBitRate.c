// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define mpv_ReportError MPVERR_SetCode
#include "dw4/cri/mpv_ob.h" /* Outbreak's layout */
#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

int mpv_ReportError(MpvHn *mpv, int code);

// src: DW4 src/cri/mpvapi.c MPV_GetBitRate
int MPV_GetBitRate(MpvHn *mpv, int *bitRate)  {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020D);
    }
    *bitRate = mpv->bitRate;
    return 0;
}

/* Copies the stream's picture attributes (84 bytes) to the caller. */
// src: DW4 src/cri/mpvapi.c MPV_GetPicAtr
int MPV_copy_public_video_metadata_84_bytes_candidate(MpvHn *mpv, M2vPicAtr *picatr)  {
    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020C);
    }
    *picatr = mpv->picInf;
    return 0;
}

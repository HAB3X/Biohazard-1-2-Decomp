// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#define mpv_ReportError MPVERR_SetCode
#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

int mpv_ReportError(MpvHn *mpv, int code);

/* Finds the next picture, group, sequence header or sequence end in a buffer; *ofst gets its offset,
 * or the buffer's length when there is none. */
// src: DW4 src/cri/mpvapi.c MPV_SkipFrm
int MPV_SkipFrm(MpvHn *mpv, SfdSjChunk *buf, int *ofst)  {
    char *data;
    int len;
    char *hit;
    int code;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError(0, 0xFF03020A);
    }
    data = buf->data;
    len = buf->len;
    hit = MPV_SearchDelim(data, len, 0xCC);
    code = 0xFF030305;
    if (hit == 0) {
        *ofst = len;
    } else {
        *ofst = hit - data;
        code = 0;
    }
    return mpv_ReportError(mpv, code);
}

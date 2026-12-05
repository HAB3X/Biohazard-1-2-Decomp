// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpvapi.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mpv.h"
#include "dw4/cri/sj.h"

int mpv_ReportError__as_M2VERR_SetCode(MpvHn *mpv, int code) __asm__("M2VERR_SetCode");

int MPVLIB_CheckHn__as_M2VLIB_CheckHn(MpvHn *hn) __asm__("M2VLIB_CheckHn");

int mpv_ReportError__as_M2VERR_SetCode(MpvHn *mpv, int code);

/* As MPV_SkipFrm, skipping through a stream joint up to the delimiter. */
// src: DW4 src/cri/mpvapi.c MPV_SkipFrmSj
int MPV_SkipFrmSj(MpvHn *mpv, SfdSj *sj) __asm__("m2v_SkipFrm");

int MPV_SkipFrmSj(MpvHn *mpv, SfdSj *sj)  {
    int code;
    int kind;

    if (MPVLIB_CheckHn__as_M2VLIB_CheckHn(mpv) != 0) {
        return mpv_ReportError__as_M2VERR_SetCode(0, 0xFF03020A);
    }
    code = 0xFF030305;
    for (;;) {
        kind = MPV_GoNextDelimSj(sj);
        if (kind == 0) {
            break;
        }
        if (kind & 0xCC) {
            code = 0;
            break;
        }
        if (MPV_MoveChunk(sj, 1, 4) != 4) {
            break;
        }
    }
    return mpv_ReportError__as_M2VERR_SetCode(mpv, code);
}
